---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 294"
location: "L156"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# Sheet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:156](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:156)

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
- [[count_10]] - `defines` [EXTRACTED]
- [[flat_2]] - `defines` [EXTRACTED]
- [[meet()_1]] - `references` [EXTRACTED]
- [[n_4]] - `defines` [EXTRACTED]
- [[p_4]] - `defines` [EXTRACTED]
- [[patch_7]] - `defines` [EXTRACTED]
- [[surface.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_76]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294