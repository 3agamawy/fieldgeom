---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 334"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_334
---

# LeafKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::LeafKind` · in [[program.h]] · [include/fieldgeom/compile/program.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:30)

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
- [[Box_16]] - `case_of` [EXTRACTED]
- [[Capsule_2]] - `case_of` [EXTRACTED]
- [[Cone_3]] - `case_of` [EXTRACTED]
- [[Cylinder_2]] - `case_of` [EXTRACTED]
- [[FaceSet_16]] - `case_of` [EXTRACTED]
- [[Leaf]] - `references` [EXTRACTED]
- [[Piece_3]] - `references` [EXTRACTED]
- [[Plane_5]] - `case_of` [EXTRACTED]
- [[Revolve_1]] - `case_of` [EXTRACTED]
- [[Sphere_2]] - `case_of` [EXTRACTED]
- [[Sweep_4]] - `case_of` [EXTRACTED]
- [[Torus_2]] - `case_of` [EXTRACTED]
- [[has_axis()]] - `references` [EXTRACTED]
- [[is_primitive()_1]] - `references` [EXTRACTED]
- [[is_primitive()_2]] - `references` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[shape_of()]] - `references` [EXTRACTED]
- [[shape_of()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_334