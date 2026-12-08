---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 121"
location: "L155"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_121
---

# Sheet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:155](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:155)

```cpp
// A surface that passes through a cell, as a plane.
struct Sheet {
  Vec3 n;
  Vec3 p;
  eval::PatchId patch;
  bool flat = true;
  std::uint32_t count = 0;
};
```
<!-- context:end -->

## Connections
- [[Builder_1]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[count_2]] - `defines` [EXTRACTED]
- [[flat_1]] - `defines` [EXTRACTED]
- [[meet()_1]] - `references` [EXTRACTED]
- [[n_1]] - `defines` [EXTRACTED]
- [[p_1]] - `defines` [EXTRACTED]
- [[patch_3]] - `defines` [EXTRACTED]
- [[surface.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_68]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_121