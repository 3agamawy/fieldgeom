---
source_file: "include/fieldgeom/prim/formula_edges.h"
type: "code"
community: "Community 159"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# from_afar()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.h]] · [include/fieldgeom/prim/formula_edges.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula_edges.h:53)

```cpp
// The edge is no nearer than this, and about that far. Not for a kSpace. `space`: it is one.
FG_HOT float from_afar(const Edge* edges, std::uint32_t i, const Point& p, bool& space) {
#ifdef __CUDA_ARCH__
  const float4 a = __ldg(reinterpret_cast<const float4*>(edges + i));
  const float4 b = __ldg(reinterpret_cast<const float4*>(edges + i) + 1);
  const V at{a.x, a.y, a.z};
  const V axis{b.x, b.y, b.z};
  const float radius = a.w;
  const float cos = b.w;
#else
  const Edge& e = edges[i];
  const V at{e.at[0], e.at[1], e.at[2]};
  const V axis{e.axis[0], e.axis[1], e.axis[2]};
  const float radius = e.radius;
  const float cos = e.cos;
#endif
  space = cos == kNoEdge;
  const V d{(p.hi.x - at.x) + p.lo.x, (p.hi.y - at.y) + p.lo.y, (p.hi.z - at.z) + p.lo.z};
  const float along = dot(d, axis);
  const V flat = scaled_sum(1.0F, d, -along, axis);
  const float far = length(flat);
  float square = 0.0F;  // of the way to it
  if (cos >= kNoArc) {
    const float over = max_of(abs_of(along) - radius, 0.0F);
    square = far * far + over * over;
  } else {
    square = (far - radius) * (far - radius) + along * along;
    if (cos > kAllAround) {
#ifdef __CUDA_ARCH__
      const float4 c = __ldg(reinterpret_cast<const float4*>(edges + i) + 2);
      const V x{c.x, c.y, c.z};
      const float sin = c.w;
#else
      const V x{e.x[0], e.x[1], e.x[2]};
      const float sin = e.sin;
#endif
      const float u = dot(flat, x);
      if (u < far * cos) {  // nearest is an end of the arc
        const float v = sqrtf(max_of(far * far - u * u, 0.0F));
        const float du = u - radius * cos;
        const float dv = v - radius * sin;
        square = du * du + dv * dv + along * along;
      }
    }
  }
  return sqrtf(square) - 3.0e-6F * (abs_of(d.x) + abs_of(d.y) + abs_of(d.z) + radius) -
         1.2e-7F * (abs_of(at.x) + abs_of(at.y) + abs_of(at.z));
}
```
<!-- context:end -->

## Connections
- [[Edge]] - `references` [EXTRACTED]
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Point_4]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [INFERRED]
- [[close_look()]] - `calls` [INFERRED]
- [[dot()_2]] - `calls` [EXTRACTED]
- [[formula_edges.h]] - `contains` [EXTRACTED]
- [[length()_1]] - `calls` [INFERRED]
- [[max_of()]] - `calls` [INFERRED]
- [[scaled_sum()]] - `calls` [EXTRACTED]
- [[uint32_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159