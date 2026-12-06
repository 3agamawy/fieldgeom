---
source_file: "src/compile/compile.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# sizes_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:54)

```cpp
std::span<const Size> sizes_of(Kind k) {
  switch (k) {
    case Kind::Sphere:
      return kSphere;
    case Kind::Box:
      return kBox;
    case Kind::Cylinder:
      return kCylinder;
    case Kind::Capsule:
      return kCapsule;
    case Kind::Cone:
      return kCone;
    case Kind::Torus:
      return kTorus;
    default:
      return {};
  }
}
```
<!-- context:end -->

## Connections
- [[dot-sizes()]] - `calls` [EXTRACTED]
- [[Kind_5]] - `references` [EXTRACTED]
- [[Size]] - `references` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[span_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types