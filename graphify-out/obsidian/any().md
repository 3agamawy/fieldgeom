---
source_file: "tests/fingerprint_test.cpp"
type: "code"
community: "Community 320"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_320
---

# any()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_test.cpp]] · [tests/fingerprint_test.cpp:62](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:62)

```cpp
double any(std::mt19937_64& rng) { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; }
```
<!-- context:end -->

## Connections
- [[fingerprint_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_7]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_320