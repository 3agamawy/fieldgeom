---
source_file: "tests/surface_golden_test.cpp"
type: "code"
community: "Community 196"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# .hex()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_golden_test.cpp]] · [tests/surface_golden_test.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/tests/surface_golden_test.cpp:35)

```cpp
  std::string hex() { return fg::to_hex(sha_.finish()); }
```
<!-- context:end -->

## Connections
- [[Hasher]] - `method` [EXTRACTED]
- [[Sha256]] - `references` [INFERRED]
- [[string_123]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196