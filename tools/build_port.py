"""Build a port in a fresh pinned upstream checkout; never flash."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = json.loads((ROOT / "ports.json").read_text())

def git_blob(data):
    return hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest()

def validate():
    for target in MANIFEST["ports"]:
        folder = ROOT / "targets" / target
        port = json.loads((folder / "port.json").read_text())
        if port["origin"] != MANIFEST["revision"]:
            raise RuntimeError(f"{target}: upstream pin mismatch")
        expected = set(port["files"])
        actual = {p.relative_to(folder / "overlay").as_posix()
                  for p in (folder / "overlay").rglob("*") if p.is_file()}
        if expected != actual:
            raise RuntimeError(f"{target}: overlay manifest mismatch")
        for path, digest in port["files"].items():
            data = (folder / "overlay" / path).read_bytes()
            if git_blob(data) != digest and git_blob(data.replace(b"\r\n", b"\n")) != digest:
                raise RuntimeError(f"{target}: source provenance mismatch: {path}")
    # Compatibility integration has its own source provenance (Demo, not RAITH).
    integration = ROOT / "targets/cardputer-adv/integration"
    record = json.loads((integration / "provenance.json").read_text())
    data = (integration / "pocketos_image.py").read_bytes()
    if git_blob(data) != record["blob"] and git_blob(data.replace(b"\r\n", b"\n")) != record["blob"]:
        raise RuntimeError("Cardputer integration builder provenance mismatch")
    print("RAITH-PORTS | overlay and integration provenance PASS")

def run(*args, cwd=None):
    subprocess.check_call(args, cwd=cwd)

def build(target, env, test=False):
    validate()
    folder = ROOT / "targets" / target
    port = json.loads((folder / "port.json").read_text())
    allowed = port.get("test_environments", []) if test else port["environments"]
    if not allowed:
        raise ValueError(f"{target}: no matching test environment")
    env = env or allowed[0]
    if env not in allowed:
        raise ValueError(f"{target}: unsupported environment {env}")
    build_root = folder / ".build"
    build_root.mkdir(parents=True, exist_ok=True)
    # Fresh directory for each build: no resetting or deleting user files.
    checkout = Path(tempfile.mkdtemp(prefix="raith-", dir=build_root))
    run("git", "init", cwd=checkout)
    run("git", "remote", "add", "origin", MANIFEST["upstream"], cwd=checkout)
    rev = MANIFEST["revision"]
    run("git", "fetch", "--depth=1", "origin", rev, cwd=checkout)
    run("git", "checkout", "--detach", "FETCH_HEAD", cwd=checkout)
    actual = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=checkout, text=True).strip()
    if actual != rev:
        raise RuntimeError("Upstream pin mismatch")
    for path in port["files"]:
        src = folder / "overlay" / path
        dst = checkout / path
        if not dst.is_file():
            raise RuntimeError("Unexpected missing upstream file: "+path)
        shutil.copyfile(src, dst)
    shutil.copyfile(ROOT / "platformio.ini", checkout / "platformio.ini")
    if test:
        run("pio", "test", "-e", env, cwd=checkout)
    else:
        run("pio", "run", "-e", env, cwd=checkout)
    print(f"RAITH-PORTS | {target} / {env} {'host tests' if test else 'compile'} PASS")
    print(f"Build directory: {checkout / '.pio' / 'build' / env}")

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("target", nargs="?", choices=MANIFEST["ports"])
    parser.add_argument("environment", nargs="?")
    parser.add_argument("--verify", action="store_true")
    parser.add_argument("--test", action="store_true")
    args = parser.parse_args()
    if args.verify:
        validate()
        return
    if not args.target:
        parser.error("target required")
    build(args.target, args.environment, args.test)

if __name__ == "__main__":
    main()
