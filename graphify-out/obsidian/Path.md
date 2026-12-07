---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 232"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# Path

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:20](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:20)

```cpp
struct Path {
  // Arc: on a sphere. Tube and Rim: arcs on a torus, about the tube and about the axis.
  enum class Kind : std::uint8_t { Ray, Ruling, Arc, Tube, Rim };
  Kind kind = Kind::Ray;
  IVec3 a;           // a point of the plane the path lies in
  IVec3 m;           // the normal of that plane
  IVec3 q;           // where the path starts
  IVec3 d;           // Ray, Ruling: the way it runs. The arcs: from the centre to the start
  IVec3 o;           // Ruling: a point of the axis. The arcs: the centre
  IVec3 u;           // Ruling: from the axis towards the path. The arcs: from the centre to the end
  IVec3 s;           // Tube: from the torus's axis towards the path
  double big = 0.0;  // Tube, Rim: the radius of the tube's centre circle
  bool outer = true;  // Rim: the path is on the larger of the two circles its plane cuts
};
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Kind]] - `defines` [EXTRACTED]
- [[a_1]] - `defines` [EXTRACTED]
- [[big_1]] - `defines` [EXTRACTED]
- [[cross_edge()]] - `references` [EXTRACTED]
- [[cross_pieces()]] - `references` [EXTRACTED]
- [[d]] - `defines` [EXTRACTED]
- [[m_1]] - `defines` [EXTRACTED]
- [[o_2]] - `defines` [EXTRACTED]
- [[odd()]] - `references` [EXTRACTED]
- [[on_arc()]] - `references` [EXTRACTED]
- [[on_path()]] - `references` [EXTRACTED]
- [[outer_1]] - `defines` [EXTRACTED]
- [[q_2]] - `defines` [EXTRACTED]
- [[read_ends()]] - `references` [EXTRACTED]
- [[s_1]] - `defines` [EXTRACTED]
- [[settle()]] - `references` [EXTRACTED]
- [[trim.cpp]] - `contains` [EXTRACTED]
- [[u]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_232