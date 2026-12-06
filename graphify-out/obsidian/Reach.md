---
source_file: "include/fieldgeom/brep/tessellate.h"
type: "code"
community: "Fixture Part Writers"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# Reach

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Reach` · in [[tessellate.h]] · [include/fieldgeom/brep/tessellate.h:44](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/tessellate.h:44)

```cpp
// What decides how far a solid reaches, kept so that the solid can be measured again wherever
// an assembly places it.
struct Reach {
  struct Arc {  // an edge on a circle or an ellipse: frame.origin + a cos t x + b sin t y
    Frame3 frame;
    double a = 0.0, b = 0.0, t0 = 0.0, t1 = 0.0;
  };
  // Vertices, the ends of line edges, the polylines of B-spline edges, and the apex of a cone
  // face that has it inside with no vertex there.
  std::vector<Vec3> points;
  std::vector<Arc> arcs;
  std::uint32_t faces_beyond_edges = 0;
  std::uint32_t edges_not_measured = 0;
};
```
<!-- context:end -->

## Connections
- [[Arc]] - `contains` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[arcs]] - `defines` [EXTRACTED]
- [[edges_not_measured_2]] - `defines` [EXTRACTED]
- [[extent_of()]] - `references` [EXTRACTED]
- [[faces_beyond_edges_2]] - `defines` [EXTRACTED]
- [[points_3]] - `defines` [EXTRACTED]
- [[reach_of()]] - `references` [EXTRACTED]
- [[tessellate.h]] - `contains` [EXTRACTED]
- [[uint32_t_26]] - `references` [EXTRACTED]
- [[vector_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers