---
source_file: "include/fieldgeom/prim/formula_edges.h"
type: "code"
community: "Community 159"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# Edge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::Edge` · in [[formula_edges.h]] · [include/fieldgeom/prim/formula_edges.h:21](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula_edges.h:21)

```cpp
struct alignas(16) Edge {
  // By rows of four, as the GPU reads them. The first two are enough for most.
  float at[3];  // the middle of a line, the centre of a circle, from the design's centre
  float radius;
  float axis[3];  // the direction of a line, the axis of a circle
  float cos;      // of half the arc. kAllAround, kNoArc, or kNoEdge for a kSpace
  float x[3];     // kArc: to the middle of the arc
  float sin;
  float rest[3];  // what float32 leaves of `at`
  std::uint32_t kind;
  // The way from the edge into the one corner that is different from the other three: metal at an
  // outer edge, air at an inner one. kArc: away from the centre, along the axis.
  float into[3];
  std::uint32_t step;  // whose face is meant when the edge is nearest, and its number
  std::uint32_t face;
  std::uint32_t other;  // the second shape
  float pad[2];
};
```
<!-- context:end -->

## Connections
- [[at_13]] - `defines` [EXTRACTED]
- [[axis_1]] - `defines` [EXTRACTED]
- [[cos]] - `defines` [EXTRACTED]
- [[edge_at()]] - `references` [EXTRACTED]
- [[edge_off()]] - `references` [EXTRACTED]
- [[face_8]] - `defines` [EXTRACTED]
- [[formula_edges.h]] - `contains` [EXTRACTED]
- [[from_afar()]] - `references` [EXTRACTED]
- [[from_edge()]] - `references` [EXTRACTED]
- [[into]] - `defines` [EXTRACTED]
- [[kind_10]] - `defines` [EXTRACTED]
- [[other_1]] - `defines` [EXTRACTED]
- [[pad]] - `defines` [EXTRACTED]
- [[radius_2]] - `defines` [EXTRACTED]
- [[rest_1]] - `defines` [EXTRACTED]
- [[sin]] - `defines` [EXTRACTED]
- [[step_1]] - `defines` [EXTRACTED]
- [[to_edge()]] - `references` [EXTRACTED]
- [[uint32_t_24]] - `references` [EXTRACTED]
- [[x_10]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159