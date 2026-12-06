---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L305"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# face_count()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:305](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:305)

```cpp
int face_count(Shape s) {
  switch (s) {
    case Shape::Box:
      return 6;
    case Shape::Cylinder:
    case Shape::Capsule:
    case Shape::Cone:
      return 3;
    case Shape::Plane:
    case Shape::Sphere:
    case Shape::Torus:
      return 1;
  }
  return 0;
}
```
<!-- context:end -->

## Connections
- [[Shape_5]] - `references` [EXTRACTED]
- [[face_name()]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types