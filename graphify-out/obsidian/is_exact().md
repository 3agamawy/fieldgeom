---
source_file: "src/brep/model.cpp"
type: "code"
community: "Community 342"
location: "L65"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_342
---

# is_exact()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepmodel.cpp]] · [src/brep/model.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/model.cpp:65)

```cpp
bool is_exact(const Model& m, const Face& f) noexcept {
  if (!f.complete || f.surface >= m.surfaces.size()) return false;
  const Surface& s = m.surfaces[f.surface];
  if (!is_exact(s.kind) && !is_freeform(m, s)) return false;
  for (const Loop& loop : f.loops) {
    for (const CoEdge& ce : loop.coedges) {
      if (ce.edge >= m.edges.size()) return false;
      const Edge& e = m.edges[ce.edge];
      if (e.curve >= m.curves.size()) return false;
      const Curve& c = m.curves[e.curve];
      if (is_conic(c.kind)) continue;
      // A B-spline curve is evaluated when its numbers were read and its degree is in range.
      if (c.kind != CurveKind::BSpline || c.spline >= m.splines.size()) return false;
      const std::uint32_t degree = m.splines[c.spline].degree;
      if (degree < 1 || degree > kMaxCurveDegree) return false;
    }
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-edge()_4]] - `calls` [INFERRED]
- [[dot-surface()_3]] - `calls` [INFERRED]
- [[dot-surface()_4]] - `calls` [INFERRED]
- [[Face_29]] - `references` [EXTRACTED]
- [[Model_23]] - `references` [EXTRACTED]
- [[brepmodel.cpp]] - `contains` [EXTRACTED]
- [[check()]] - `calls` [INFERRED]
- [[fingerprint()_2]] - `calls` [INFERRED]
- [[is_conic()]] - `calls` [INFERRED]
- [[is_exact()]] - `calls` [EXTRACTED]
- [[is_freeform()]] - `calls` [EXTRACTED]
- [[make_stretch()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_342