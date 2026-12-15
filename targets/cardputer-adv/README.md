# M5Stack Cardputer ADV / ESP32-S3

Port source imported from RAITH `0fb60831df176d2e57f39c3e7c7279b5a497ba0c`.
ATUM-Ports Cardputer adapter pinned by the original build script. Physical acceptance must be recorded separately.

Build from this directory: `sh build.sh`. Requires Python 3, Git and PlatformIO Core. The shared harness prepares a dedicated pinned upstream checkout and overlays the port's own sources. No automatic upload.

New port compile acceptance and physical acceptance are pending; see upstream evidence at its original revision.

## PocketOS integration compatibility

The existing Demo image builder is preserved byte-for-byte in
integration/pocketos_image.py, with its source revision and blob recorded in
integration/provenance.json. It runs in a PlatformIO environment with the
existing .pio/demo-deps layout. It retains the original ATUM-Ports and RAITH
kernel pins and BOOT v2 format; do not silently substitute the newer reference
boot ABI. The standalone port has a separate overlay builder. Downstream
PocketOS CI is required to qualify the integration path.
