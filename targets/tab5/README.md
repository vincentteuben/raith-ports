# M5Stack TAB5 / ESP32-P4

Port source imported from RAITH `0fb60831df176d2e57f39c3e7c7279b5a497ba0c`.
Direct Arduino startup and RGB565 scanout; no ATUM P4 loader claim. Physical SD qualification is separate.

Build from this directory: `sh build.sh`. Requires Python 3, Git and PlatformIO Core. The shared harness prepares a dedicated pinned upstream checkout and overlays the port's own sources. No automatic upload.

New port compile acceptance and physical acceptance are pending; see upstream evidence at its original revision.
