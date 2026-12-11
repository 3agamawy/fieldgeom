---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 301"
location: "L168"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_301
---

# wide

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:168](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:168)

```cpp
  std::size_t other_face = 0;  // another face is named: it may be equally near
  std::size_t not_there = 0;   // and it is not: no point around the nearest one has it
  std::size_t wide = 0;        // the GPU's bound is wider than was allowed
```
<!-- context:end -->

## Connections
- [[Tally]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_301