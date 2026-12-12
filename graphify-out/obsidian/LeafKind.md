---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 215"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_215
---

# LeafKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::LeafKind` · in [[program.h]] · [include/fieldgeom/compile/program.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:31)

```cpp
enum class LeafKind : std::uint8_t {
  Plane,
  Sphere,
  Box,
  Cylinder,
  Capsule,
  Cone,
  Torus,
  Revolve,
  FaceSet,
  Sweep
};
```
<!-- context:end -->

## Connections
- [[Box_9]] - `case_of` [EXTRACTED]
- [[Capsule_2]] - `case_of` [EXTRACTED]
- [[Cone_2]] - `case_of` [EXTRACTED]
- [[Cylinder_2]] - `case_of` [EXTRACTED]
- [[FaceSet_10]] - `case_of` [EXTRACTED]
- [[Leaf]] - `references` [EXTRACTED]
- [[Piece_3]] - `references` [EXTRACTED]
- [[Plane_6]] - `case_of` [EXTRACTED]
- [[Revolve_1]] - `case_of` [EXTRACTED]
- [[Sphere_2]] - `case_of` [EXTRACTED]
- [[Sweep_2]] - `case_of` [EXTRACTED]
- [[Torus_2]] - `case_of` [EXTRACTED]
- [[has_axis()]] - `references` [EXTRACTED]
- [[is_primitive()_1]] - `references` [EXTRACTED]
- [[is_primitive()_2]] - `references` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[shape_of()_1]] - `references` [EXTRACTED]
- [[shape_of()_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_215