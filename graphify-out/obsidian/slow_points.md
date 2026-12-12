---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 438"
location: "L367"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_438
---

# slow_points

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:367](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:367)

```cpp
  double from;                 // the x where the slow side begins
  mutable double longest = 0;  // seconds one call took for its slow points
  mutable std::size_t slow_points = 0;
```
<!-- context:end -->

## Connections
- [[SlowOnOneSide]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_438