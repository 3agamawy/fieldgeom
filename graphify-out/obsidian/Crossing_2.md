---
source_file: "src/mesh/export.cpp"
type: "code"
community: "Community 462"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_462
---

# Crossing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.cpp]] · [src/mesh/export.cpp:99](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/export.cpp:99)

```cpp
struct Crossing {
  Vec3 point;
  Vec3 normal;  // the field's gradient: out of the material
  PatchId patch;
};
```
<!-- context:end -->

## Connections
- [[PatchId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[export.cpp]] - `contains` [EXTRACTED]
- [[normal_12]] - `defines` [EXTRACTED]
- [[patch_13]] - `defines` [EXTRACTED]
- [[point_18]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_462