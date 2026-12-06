---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 99"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_99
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
- [[Box_9]] - `case_of` [EXTRACTED]
- [[Capsule_2]] - `case_of` [EXTRACTED]
- [[Complement]] - `case_of` [EXTRACTED]
- [[Cone_3]] - `case_of` [EXTRACTED]
- [[Cylinder_3]] - `case_of` [EXTRACTED]
- [[Difference]] - `case_of` [EXTRACTED]
- [[FaceSet_7]] - `case_of` [EXTRACTED]
- [[Intersection]] - `case_of` [EXTRACTED]
- [[Node]] - `references` [EXTRACTED]
- [[Offset_1]] - `case_of` [EXTRACTED]
- [[Plane_5]] - `case_of` [EXTRACTED]
- [[Profile2D]] - `case_of` [EXTRACTED]
- [[Revolve_1]] - `case_of` [EXTRACTED]
- [[Scale_2]] - `case_of` [EXTRACTED]
- [[Sphere_3]] - `case_of` [EXTRACTED]
- [[Sweep_4]] - `case_of` [EXTRACTED]
- [[Torus_3]] - `case_of` [EXTRACTED]
- [[Transform_3]] - `case_of` [EXTRACTED]
- [[Union]] - `case_of` [EXTRACTED]
- [[graph.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_99