"""Shared RAITH/ATUM dependency and strict native kernel builder for Waveshare V1."""
from pathlib import Path
import re
import struct
import subprocess
import zlib

ATUM_REV = "235cc76ee0e51faa3487a875a4f2c26d9e31c93a"
ATUM_PORT_REV = "b2183366ef0281858ea4f9c1ed6cfac946da9abd"
RAITH_REV = "0fb60831df176d2e57f39c3e7c7279b5a497ba0c"
def checkout(root,name,repo,rev):
    path=root/name
    if not (path/".git").is_dir():
        path.mkdir(parents=True,exist_ok=True)
        subprocess.check_call(["git","init",str(path)])
        subprocess.check_call(["git","-C",str(path),"remote","add","origin","https://github.com/"+repo+".git"])
    if subprocess.call(["git","-C",str(path),"cat-file","-e",rev+"^{commit}"]):
        subprocess.check_call(["git","-C",str(path),"fetch","--depth=1","origin",rev])
    subprocess.check_call(["git","-C",str(path),"checkout","--detach",rev])
    head=subprocess.check_output(["git","-C",str(path),"rev-parse","HEAD"],text=True).strip()
    if head!=rev: raise RuntimeError("Dependency revision mismatch: "+name)
    return path

def build(env,source_dir=None):
    project=Path(env.subst("$PROJECT_DIR"))
    source_dir=Path(source_dir) if source_dir is not None else project
    root=project/".pio/waveshare-deps"
    root.mkdir(parents=True,exist_ok=True)
    atum=checkout(root,"atum","vincentteuben/atum",ATUM_REV)
    ap=checkout(root,"atum-ports","vincentteuben/atum-ports",ATUM_PORT_REV)
    raith=checkout(root,"raith","vincentteuben/raith",RAITH_REV)
    port=ap/"targets/waveshare-amoled-18"
    bd=Path(env.subst("$BUILD_DIR")).resolve()
    bd.mkdir(parents=True,exist_ok=True)
    env.Prepend(CPPPATH=[str(atum/"include"),str(atum/"src"),str(raith/"include"),str(port/"include"),str(bd)])
    package=env.PioPlatform().get_package_dir("toolchain-xtensa-esp32s3")
    if not package: raise RuntimeError("Missing Xtensa-S3 toolchain")
    def tool(n):
        p=Path(package)/"bin"/("xtensa-esp32s3-elf-"+n)
        return str(p if p.exists() else p.with_suffix(".exe"))
    obj=bd/"raith.o";elf=bd/"raith-flat.elf";raw=bd/"raith.bin";ld=bd/"raith-flat.ld"
    ld.write_text("ENTRY(kernel)\nSECTIONS { . = 0; .text : { *(.literal .literal.*) *(.text.kernel) *(.text .text.*) } }\n")
    subprocess.check_call([tool("g++"),"-std=c++11","-c","-O2","-ffreestanding","-fno-exceptions","-fno-rtti",
        "-fno-stack-protector","-fno-unwind-tables","-fno-asynchronous-unwind-tables","-fno-builtin",
        "-fno-jump-tables","-mtext-section-literals","-DRAITH_WAVESHARE_FUSED_DELTA=1","-I"+str(source_dir/"include"),"-I"+str(raith/"include"),str(raith/"kernel/flat.cpp"),"-o",str(obj)])
    relocs=subprocess.check_output([tool("objdump"),"-r","-j",".text.kernel",str(obj)],text=True)
    for line in relocs.splitlines():
        m=re.match(r"^\s*[0-9a-fA-F]+\s+(R_XTENSA_\S+)\s+(\S+)",line)
        if m and not (m[1]=="R_XTENSA_SLOT0_OP" and m[2].startswith(".text.kernel")):
            raise RuntimeError("Non-flat kernel relocation: "+line)
    subprocess.check_call([tool("ld"),"-T",str(ld),"--no-undefined","-o",str(elf),str(obj)])
    sections=subprocess.check_output([tool("objdump"),"-h",str(elf)],text=True)
    for line in sections.splitlines():
        m=re.match(r"^\s*\d+\s+(\.\S+)\s+([0-9a-fA-F]+)",line)
        if m and int(m[2],16) and m[1].startswith((".rodata",".data",".bss",".literal",".got",".plt")):
            raise RuntimeError("Unexpected kernel section: "+line)
    symbols=subprocess.check_output([tool("nm"),"-P",str(elf)],text=True)
    entry=[line.split() for line in symbols.splitlines() if line.split() and line.split()[0]=="kernel"]
    if len(entry)!=1: raise RuntimeError("Missing kernel symbol")
    offset=int(entry[0][2],16)
    disasm=subprocess.check_output([tool("objdump"),"-d","-j",".text",str(elf)],text=True)
    if not re.search(r"\bentry\s",disasm) or not re.search(r"\bretw(?:\.n)?\b",disasm):raise RuntimeError("Wrong Xtensa ABI")
    subprocess.check_call([tool("objcopy"),"-O","binary","-j",".text",str(elf),str(raw)])
    payload=raw.read_bytes()
    if not 0<len(payload)<=1004 or offset%4 or offset>=len(payload):raise RuntimeError("Invalid kernel size or entry")
    image=pack(payload,offset)
    (bd/"raith.img").write_bytes(image)
    (bd/"waveshare_raith_image.h").write_text("#pragma once\n#include <stdint.h>\nstatic const uint8_t waveshare_raith_image[]={"+",".join("0x%02x"%b for b in image)+"};\n")
    print("RAITH / ATUM BOOT v4 image:",len(image),"bytes; entry",offset)

def pack(payload,offset):
    header=struct.pack("<4sHHII",b"BOOT",4,5,len(payload),offset)
    return header+struct.pack("<I",zlib.crc32(header+payload))+payload

if "Import" in globals():
    Import("env")
    build(env)
