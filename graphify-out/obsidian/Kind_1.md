---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Expected Edge Data"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Edge_Data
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
- [[Box_3]] - `case_of` [EXTRACTED]
- [[Capsule_1]] - `case_of` [EXTRACTED]
- [[Complement]] - `case_of` [EXTRACTED]
- [[Cone_2]] - `case_of` [EXTRACTED]
- [[Cylinder_2]] - `case_of` [EXTRACTED]
- [[Difference]] - `case_of` [EXTRACTED]
- [[FaceSet_3]] - `case_of` [EXTRACTED]
- [[Intersection]] - `case_of` [EXTRACTED]
- [[Node]] - `references` [EXTRACTED]
- [[Offset]] - `case_of` [EXTRACTED]
- [[Plane_2]] - `case_of` [EXTRACTED]
- [[Profile2D]] - `case_of` [EXTRACTED]
- [[Revolve_1]] - `case_of` [EXTRACTED]
- [[Scale]] - `case_of` [EXTRACTED]
- [[Sphere_2]] - `case_of` [EXTRACTED]
- [[Sweep_2]] - `case_of` [EXTRACTED]
- [[Torus_2]] - `case_of` [EXTRACTED]
- [[Transform]] - `case_of` [EXTRACTED]
- [[Union]] - `case_of` [EXTRACTED]
- [[graph.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Edge_Data