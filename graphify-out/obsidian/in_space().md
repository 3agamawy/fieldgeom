---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L833"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# in_space()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:833](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:833)

```cpp
// How near a curve can be that is no line and no circle, if that is less than `most`.
FG_HOT float in_space(const View& v, std::uint32_t i, const Point& p, float most) {
  const Edge e = edge_at(v.edges, i);
  const float least = length(from_edge(e, p)) * (1.0F - 1.0e-6F) - e.radius;
  if (least >= most) {
    return most;
  }
  const Step one = step_at(v, e.step);
  const Step two = step_at(v, e.other);
  const V q = into(one, p);
  const V r = into(two, p);
  return max_of(least, max_of(abs_of(distance(one, q)) - off_at(one, q),
                              abs_of(distance(two, r)) - off_at(two, r)));
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [EXTRACTED]
- [[close_look()]] - `calls` [EXTRACTED]
- [[distance()]] - `calls` [EXTRACTED]
- [[edge_at()]] - `calls` [INFERRED]
- [[from_edge()]] - `calls` [INFERRED]
- [[into()]] - `calls` [EXTRACTED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[off_at()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[step_at()]] - `calls` [EXTRACTED]
- [[uint32_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163