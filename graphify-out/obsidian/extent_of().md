---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Bounding Box Reach"
location: "L285"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Bounding_Box_Reach
---

# extent_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:285](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:285)

```cpp
Extent extent_of(const Reach& r, const Transform& placement) {
  Extent out;
  out.faces_beyond_edges = r.faces_beyond_edges;
  out.edges_not_measured = r.edges_not_measured;
  for (const Vec3& p : r.points) grow(out, to_world(placement, p));
  for (const Reach::Arc& arc : r.arcs) {
    const Frame3 f = compose(placement, arc.frame);
    const auto at = [&](double t) {
      return f.origin + (arc.a * std::cos(t)) * f.x + (arc.b * std::sin(t)) * f.y;
    };
    grow(out, at(arc.t0));
    grow(out, at(arc.t1));
    // Along each coordinate the curve is furthest out where its derivative there is zero, at
    // one parameter and half a turn on. Those that the edge covers count.
    const double lo = std::min(arc.t0, arc.t1);
    const double hi = std::max(arc.t0, arc.t1);
    const double along_x[3] = {f.x.x, f.x.y, f.x.z};
    const double along_y[3] = {f.y.x, f.y.y, f.y.z};
    for (int axis = 0; axis < 3; ++axis) {
      const double peak = std::atan2(arc.b * along_y[axis], arc.a * along_x[axis]);
      for (const double t : {peak, peak + kPi}) {
        const double inside = t - 2.0 * kPi * std::floor((t - lo) / (2.0 * kPi));
        if (inside <= hi) grow(out, at(inside));
      }
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Extent]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - `rationale_for` [INFERRED]
- [[Reach]] - `references` [EXTRACTED]
- [[Solid_2]] - `references` [EXTRACTED]
- [[Transform]] - `references` [EXTRACTED]
- [[at]] - `calls` [INFERRED]
- [[compose()]] - `calls` [INFERRED]
- [[extent_of()]] - `calls` [EXTRACTED]
- [[grow()]] - `calls` [EXTRACTED]
- [[reach_of()]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]
- [[to_world()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Bounding_Box_Reach