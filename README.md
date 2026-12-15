# RAITH Ports

Independent platform qualification for [RAITH](https://github.com/vincentteuben/raith), following [ATUM Ports](https://github.com/vincentteuben/atum-ports).

ATUM and RAITH share reference targets: NULL, Ubuntu, Windows, iPad/WASM and LLM/WASM. Reference implementations and PocketOS-Contracts remain upstream. Embedded and challenging platform qualification belongs here. Ports pin upstream revisions; existing upstream build entry points remain available until consumers have migrated and replacement CI is green.

| Target | Source | Port compile | Physical |
| --- | --- | --- | --- |
| [TAB5](targets/tab5) | imported | pending | see target record |
| [Cardputer ADV](targets/cardputer-adv) | imported | pending | see target record |
| [CrowPanel](targets/crowpanel) | imported | pending | see target record |
| [ATmega328P](targets/atmega328p) | imported | pending | see target record |
| [Arduino Due](targets/arduino-due) | imported | pending | see target record |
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
