---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 320"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_320
---

# any()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:89](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:89)

```cpp
double any(std::mt19937_64& rng) { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; }
```
<!-- context:end -->

## Connections
- [[mt19937_64_10]] - `references` [EXTRACTED]
- [[shape_fingerprint_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_320