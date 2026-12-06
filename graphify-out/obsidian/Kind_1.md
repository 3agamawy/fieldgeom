---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 116"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# Kind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Kind` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:64)

```cpp
enum class Kind : std::uint8_t {
  Plane,
  Sphere,
  Box,
  Cylinder,
  Capsule,
  Cone,
  Torus,
  Profile2D,
  Revolve,
  FaceSet,
  Transform,
  Scale,
  Union,
  Intersection,
  Difference,
  Complement,
  Offset,
  Sweep,
};
```
<!-- context:end -->

## Connections
- [[Box_2]] - `case_of` [EXTRACTED]
- [[Capsule]] - `case_of` [EXTRACTED]
- [[Complement]] - `case_of` [EXTRACTED]
- [[Cone]] - `case_of` [EXTRACTED]
- [[Cylinder]] - `case_of` [EXTRACTED]
- [[Difference]] - `case_of` [EXTRACTED]
- [[FaceSet_2]] - `case_of` [EXTRACTED]
- [[Graphadd()]] - `references` [EXTRACTED]
- [[Intersection]] - `case_of` [EXTRACTED]
- [[Node]] - `references` [EXTRACTED]
- [[Offset]] - `case_of` [EXTRACTED]
- [[Plane]] - `case_of` [EXTRACTED]
- [[Profile2D]] - `case_of` [EXTRACTED]
- [[Revolve]] - `case_of` [EXTRACTED]
- [[Scale_1]] - `case_of` [EXTRACTED]
- [[Sphere]] - `case_of` [EXTRACTED]
- [[Sweep_1]] - `case_of` [EXTRACTED]
- [[Torus]] - `case_of` [EXTRACTED]
- [[Transform_1]] - `case_of` [EXTRACTED]
- [[Union]] - `case_of` [EXTRACTED]
- [[graph.h]] - `contains` [EXTRACTED]
- [[has_kind()]] - `references` [EXTRACTED]
- [[is_boolean()]] - `references` [EXTRACTED]
- [[is_primitive()]] - `references` [EXTRACTED]
- [[kind_name()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116