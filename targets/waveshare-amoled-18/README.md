# RAITH Waveshare ESP32-S3-Touch-AMOLED-1.8 V1
Independent candidate for the **SH8601 / FT3168** revision, not CO5300/CST820.
ATUM-Ports provides the shared panel/touch driver; this port compiles the
pinned upstream RAITH freestanding Xtensa kernel into a strict BOOT v4 image,
installs it in the existing ATUM BURNER NVS slot, verifies readback and calls
the actual ATUM loader. Separate PSRAM native-word and wire-order buffers
at 368×448 (329,728 bytes each); bounded internal DMA scanout.

```sh
python3 test/image.py
pio run -e waveshare_amoled_18
pio run -e waveshare_amoled_18 -t upload
pio device monitor -b 115200
```

Qualification: inspect RGB565 red, green, blue, white and black vertical bars;
touch both corners, release, repeat; insert known SD card and check capacity;
repeat on USB power and without serial monitor; power-cycle to exercise
unchanged stored native image. No automatic formatting, no audio advertised.
CI build != visible pixels or physical acceptance. This new target owns its
own native build rather than modifying the imported legacy overlay matrix.

Performance candidate: the same upstream flat kernel uses a target-local
pixel conversion header with aligned 32-bit paired byte swaps, canonical
byte fallback for unaligned buffers and odd tails. Host regression checks
all RGB565 values, alignment, byte guards and exact in-place aliasing.
The native BOOT v4 image and ATUM integrity/relocation checks remain intact.

### Fused exact wire delta
The board-specialized flat kernel compares converted RGB565 words directly
against its previous wire buffer. It writes only changed pairs, and reports a
conservative half-open logical damage rectangle via a private 28-byte metadata
tail owned by Runtime. First frame and rotation force a complete conversion.
The public RAITH kernel context and ATUM BOOT format do not change; the target
macro is confined to the pinned flat kernel build. The host regression executes
the real upstream kernel through the normal callbacks and checks every output
pixel, unchanged frames, disjoint changes and both logical dimensions.
