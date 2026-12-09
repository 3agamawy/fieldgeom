---
source_file: "include/fieldgeom/prim/formula_edges.h"
type: "code"
community: "Community 159"
location: "L116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# to_edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.h]] · [include/fieldgeom/prim/formula_edges.h:116](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula_edges.h:116)

```cpp
// The way from the point to the nearest place on the edge. `into`: see Edge. At the end of an edge
// there is a third face, so there it also leads back along the edge.
FG_HOT V to_edge(const Edge& e, V d, V& into) {
  const V axis{e.axis[0], e.axis[1], e.axis[2]};
  const float along = dot(d, axis);
  if (e.kind == kLine) {
    const float t = along > e.radius ? e.radius : (along < -e.radius ? -e.radius : along);
    const float back =
        e.radius > 0.0F ? (along >= e.radius ? -1.0F : (along <= -e.radius ? 1.0F : 0.0F)) : 0.0F;
    into = scaled_sum(1.0F, {e.into[0], e.into[1], e.into[2]}, back, axis);
    return {t * axis.x - d.x, t * axis.y - d.y, t * axis.z - d.z};
  }
  const V x{e.x[0], e.x[1], e.x[2]};
  const V flat = scaled_sum(1.0F, d, -along, axis);
  const float far = length(flat);
  V u = far > 0.0F ? V{flat.x / far, flat.y / far, flat.z / far} : x;
  V back{0.0F, 0.0F, 0.0F};
  if (dot(u, x) <= e.cos) {
    const V y{axis.y * x.z - axis.z * x.y, axis.z * x.x - axis.x * x.z,
              axis.x * x.y - axis.y * x.x};
    const float side = dot(u, y) < 0.0F ? -1.0F : 1.0F;
    u = scaled_sum(e.cos, x, side * e.sin, y);
    back = scaled_sum(e.sin, x, -side * e.cos, y);
  }
  into = scaled_sum(1.0F, scaled_sum(e.into[0], u, e.into[1], axis), 1.0F, back);
  return {e.radius * u.x - d.x, e.radius * u.y - d.y, e.radius * u.z - d.z};
}
```
<!-- context:end -->

## Connections
- [[Edge]] - `references` [EXTRACTED]
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[close_look()]] - `calls` [INFERRED]
- [[dot()_1]] - `calls` [EXTRACTED]
- [[formula_edges.h]] - `contains` [EXTRACTED]
- [[length()_1]] - `calls` [INFERRED]
- [[scaled_sum()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159