---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L241"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# param_count()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:241](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:241)

```cpp
int param_count(Shape s) {
  switch (s) {
    case Shape::Plane:
      return 4;
    case Shape::Sphere:
      return 1;
    case Shape::Box:
    case Shape::Cone:
      return 3;
    case Shape::Cylinder:
    case Shape::Capsule:
    case Shape::Torus:
      return 2;
  }
  return 0;
}
```
<!-- context:end -->

## Connections
- [[Shape_5]] - `references` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types