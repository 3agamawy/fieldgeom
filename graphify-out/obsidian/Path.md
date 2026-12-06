---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L16"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# Path

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:16](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:16)

```cpp
struct Path {
  enum class Kind : std::uint8_t { Ray, Ruling, Arc };
  Kind kind = Kind::Ray;
  IVec3 a;  // a point of the plane the path lies in
  IVec3 m;  // the normal of that plane
  IVec3 q;  // where the path starts
  IVec3 d;  // Ray, Ruling: the way it runs. Arc: from the centre to its start
  IVec3 o;  // Ruling: a point of the axis. Arc: the centre
  IVec3 u;  // Ruling: from the axis towards the path. Arc: from the centre to its end
};
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Kind]] - `defines` [EXTRACTED]
- [[a_2]] - `defines` [EXTRACTED]
- [[cross_edge()]] - `references` [EXTRACTED]
- [[d]] - `defines` [EXTRACTED]
- [[m_1]] - `defines` [EXTRACTED]
- [[o_1]] - `defines` [EXTRACTED]
- [[odd()]] - `references` [EXTRACTED]
- [[on_path()]] - `references` [EXTRACTED]
- [[q]] - `defines` [EXTRACTED]
- [[trim.cpp]] - `contains` [EXTRACTED]
- [[u]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders