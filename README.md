# RAITH Ports

## License — MIT

RAITH Ports is free to use, modify, distribute and commercialize under the [MIT License](LICENSE), including in closed-source products. Retain the copyright and permission notices as required by MIT. Third-party components retain their own licenses.

### A little request from the creator

<img src="license/crown.svg" alt="Vincent Teuben's original crown" width="100">

If RAITH Ports becomes part of your creation, I kindly ask you to display my original crown somewhere in your product, splash screen or About page, and credit me by name.

This is a personal request, not a licensing requirement.

Build whatever you dream of. Just leave a little sparkle.

**Vincent Teuben**  
vincentteuben@gmail.com

Original artwork: [SVG](license/crown.svg) · [PNG](license/crown.png). See [attribution and project policy](license/ATTRIBUTION.md).

Independent platform qualification for [RAITH](https://github.com/vincentteuben/raith), following [ATUM Ports](https://github.com/vincentteuben/atum-ports).

ATUM and RAITH share reference targets: NULL, Ubuntu, Windows, iPad/WASM and LLM/WASM. Reference implementations and PocketOS-Contracts remain upstream. Embedded and challenging platform qualification belongs here. Ports pin upstream revisions; existing upstream build entry points remain available until consumers have migrated and replacement CI is green.

| Target | Source | Port compile | Physical |
| --- | --- | --- | --- |
| [TAB5](targets/tab5) | imported | baseline PASS | see target record |
| [Cardputer ADV](targets/cardputer-adv) | imported | baseline PASS | see target record |
| [Waveshare AMOLED 1.8 V1](targets/waveshare-amoled-18) | new native port | candidate | pending |
| [CrowPanel](targets/crowpanel) | imported | baseline PASS | see target record |
| [ATmega328P](targets/atmega328p) | imported | baseline PASS | see target record |
| [Arduino Due](targets/arduino-due) | imported | baseline PASS | see target record |
| Android native | planned | — | — |
| iPadOS native | planned | — | — |
| Nintendo Switch 2 | planned | — | — |

Upstream RAITH baseline: `0fb60831df176d2e57f39c3e7c7279b5a497ba0c`. Contracts baseline: `dfc745064b8c35850cfd7b109e4a51248aeea5d0`.
Each target's port.json records exact imported Git blob hashes. This first qualification phase requires unchanged imported sources; future port modifications must update the manifest with reviewed provenance. The Ports build owns its PlatformIO configuration and overlays hardware sources onto a fresh pinned checkout of the upstream runtime. No upstream dependency on RAITH-Ports.

Implementation, compile acceptance and physical acceptance are distinct. No automatic upload or formatting.

## Build

    python3 tools/build_port.py --verify
    sh targets/tab5/build.sh

The shared build harness pins and verifies the upstream checkout; no paid services or API credentials are required by the harness. GitHub Actions uses standard public repository runners.

## Qualification baseline

[Run 49434642984](https://github.com/vincentteuben/raith-ports/actions/runs/49434642984) at `d73862f0a63bd5ac64a924190bd5676aa2806eff`: provenance and all five primary firmware compile jobs passed. Seventeen imported source blobs match RAITH 0fb6083 exactly. This is compilation evidence, not physical acceptance.

The expanded qualification matrix also covers the SH1106, CrowPanel touch and I2C variants. Firmware artifacts are published for manual testing, never flashed automatically. New expanded matrix results are not part of the frozen baseline above.

The CrowPanel port also qualifies the original native framebuffer and GT911
regressions using `python3 tools/build_port.py crowpanel --test`.
The Cardputer integration image builder is validated alongside source overlays.
