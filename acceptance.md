# RAITH-Ports acceptance record

Baseline d73862f0a63bd5ac64a924190bd5676aa2806eff.
Upstream RAITH 0fb60831df176d2e57f39c3e7c7279b5a497ba0c.
[GitHub Actions evidence](https://github.com/vincentteuben/raith-ports/actions/runs/49434642984).

| Check | Job ID | Result |
| --- | --- | --- |
| Provenance | 152168313649 | PASS |
| ATmega328P | 152168367851 | PASS |
| TAB5 | 152168367853 | PASS |
| Arduino Due | 152168367886 | PASS |
| CrowPanel | 152168367925 | PASS |
| Cardputer ADV | 152168367988 | PASS |

17 of 17 overlay blob hashes independently compared against upstream tree.
No fresh physical acceptance is claimed. Expanded diagnostic builds and
firmware artifacts are separate qualification gates. PocketOS TAB5 downstream
migration uses the qualified port header snapshot, not the latest untested
revision. No automatic hardware flashing or persistent storage changes.
