---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 117"
location: "L204"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_117
---

# planar_area()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:204](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:204)

```cpp
// Twice the area enclosed by the loops of a planar face, seen from the side its normal points to.
// Positive when the loops run with the face on their left. False when it cannot be computed.
bool planar_area(const Model& m, const Face& face, double& twice_area) {
  const Surface& plane = m.surfaces[face.surface];
  twice_area = 0.0;
  bool any = false;
  for (const Loop& loop : face.loops) {
    double first_u = 0.0, first_v = 0.0, prev_u = 0.0, prev_v = 0.0;
    bool have = false;
    for (const CoEdge& ce : loop.coedges) {
      if (!valid(m, ce)) return false;
      const Edge& e = m.edges[ce.edge];
      const int steps = steps_along(m, e);
      if (steps == 0) return false;
      const double from = ce.reversed ? e.t1 : e.t0;
      const double to = ce.reversed ? e.t0 : e.t1;
      for (int k = 0; k < steps; ++k) {
        Vec3 p;
        if (!point_on(m, e, from + (to - from) * k / steps, p) || !is_finite(p)) return false;
        const Vec3 d = p - plane.frame.origin;
        const double u = dot(d, plane.frame.x);
        const double v = dot(d, plane.frame.y);
        if (have) {
          twice_area += prev_u * v - u * prev_v;
        } else {
          first_u = u;
          first_v = v;
          have = true;
        }
        prev_u = u;
        prev_v = v;
      }
    }
    if (have) {
      twice_area += prev_u * first_v - first_u * prev_v;
      any = true;
    }
  }
  if (!face.same_sense) twice_area = -twice_area;
  return any;
}
```
<!-- context:end -->

## Connections
- [[Face_3]] - `references` [EXTRACTED]
- [[Model_3]] - `references` [EXTRACTED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[check()]] - `calls` [EXTRACTED]
- [[point_on()]] - `calls` [INFERRED]
- [[steps_along()]] - `calls` [INFERRED]
- [[turn_loops()]] - `calls` [EXTRACTED]
- [[valid()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_117