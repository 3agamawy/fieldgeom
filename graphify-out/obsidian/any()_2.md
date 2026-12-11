---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 293"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# any()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:59](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:59)

```cpp
double any(std::mt19937_64& rng) { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; }
```
<!-- context:end -->

## Connections
- [[mt19937_64_9]] - `references` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293