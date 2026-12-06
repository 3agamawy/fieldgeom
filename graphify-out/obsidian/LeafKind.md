---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 147"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_147
---

# LeafKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::LeafKind` · in [[program.h]] · [include/fieldgeom/compile/program.h:28](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:28)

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
- [[Box_3]] - `case_of` [EXTRACTED]
- [[Capsule]] - `case_of` [EXTRACTED]
- [[Cone]] - `case_of` [EXTRACTED]
- [[Cylinder]] - `case_of` [EXTRACTED]
- [[FaceSet_3]] - `case_of` [EXTRACTED]
- [[Leaf]] - `references` [EXTRACTED]
- [[Plane_1]] - `case_of` [EXTRACTED]
- [[Revolve]] - `case_of` [EXTRACTED]
- [[Sphere]] - `case_of` [EXTRACTED]
- [[Sweep_1]] - `case_of` [EXTRACTED]
- [[Torus]] - `case_of` [EXTRACTED]
- [[has_axis()]] - `references` [EXTRACTED]
- [[is_primitive()_2]] - `references` [EXTRACTED]
- [[is_primitive()_1]] - `references` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[shape_of()_1]] - `references` [EXTRACTED]
- [[shape_of()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_147