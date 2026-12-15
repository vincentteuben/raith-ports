# Elecrow CrowPanel ESP32-S3

Port source imported from RAITH `0fb60831df176d2e57f39c3e7c7279b5a497ba0c`.
Original ATUM-backed native runtime, touch and isolated I2C diagnostic profiles.

Build from this directory: `sh build.sh`. Requires Python 3, Git and PlatformIO Core. The shared harness prepares a dedicated pinned upstream checkout and overlays the port's own sources. No automatic upload.

New port compile acceptance and physical acceptance are pending; see upstream evidence at its original revision.

## Host regression

Run `python3 tools/build_port.py crowpanel --test` from the repository root,
or `sh build.sh --test` from this target. The original seven native Unity
checks are imported unchanged, including GT911 packet validation and axis
mapping. The port now owns this regression without requiring connected hardware.
Existing reference tests remain until this replacement passes independently.
