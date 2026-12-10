---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# Surface

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:28](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:28)

```cpp
struct Surface {
  enum Kind { kPlane, kCylinder, kCone, kBall, kRing } kind;
  Vec3 c;          // a point of the plane, the centre, or the tip of the cone
  Vec3 n;          // normal or axis. A cone opens along it
  double r = 0.0;  // radius. Cone: the radius one millimetre from the tip
  double tube = 0.0;
  std::uint32_t step = 0;
  std::uint32_t face = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-around()]] - `references` [EXTRACTED]
- [[dot-blank()]] - `references` [EXTRACTED]
- [[dot-circle()]] - `references` [EXTRACTED]
- [[dot-corner()_1]] - `references` [EXTRACTED]
- [[dot-far_from()]] - `references` [EXTRACTED]
- [[dot-line()_1]] - `references` [EXTRACTED]
- [[dot-meet()]] - `references` [EXTRACTED]
- [[dot-meet_plane()]] - `references` [EXTRACTED]
- [[dot-meet_somehow()]] - `references` [EXTRACTED]
- [[dot-meet_turned()]] - `references` [EXTRACTED]
- [[dot-normal()]] - `references` [EXTRACTED]
- [[dot-off_face()]] - `references` [EXTRACTED]
- [[dot-walk()_1]] - `references` [EXTRACTED]
- [[Finder]] - `references` [EXTRACTED]
- [[Kind_1]] - `defines` [EXTRACTED]
- [[Trace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[c_4]] - `defines` [EXTRACTED]
- [[face_24]] - `defines` [EXTRACTED]
- [[formula_edges.cpp]] - `contains` [EXTRACTED]
- [[n_3]] - `defines` [EXTRACTED]
- [[r_1]] - `defines` [EXTRACTED]
- [[step_5]] - `defines` [EXTRACTED]
- [[tube_1]] - `defines` [EXTRACTED]
- [[uint32_t_54]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28