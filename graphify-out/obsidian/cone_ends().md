---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 290"
location: "L134"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_290
---

# cone_ends()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:134](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:134)

```cpp
// The radii of a cone face at its two ends: of its circles about the axis, or else where its
// edges come nearest to the apex and go farthest from it. 0 at an apex that the face holds.
void cone_ends(const brep::Model& m, const brep::Face& face, const brep::Surface& s, double& lo,
               double& hi) {
  lo = kInf;
  hi = -kInf;
  const double r0 = s.params[0];
  const double rise = std::tan(s.params[1]);
  for (const brep::Loop& loop : face.loops) {
    if (loop.coedges.empty()) {
      lo = 0.0;  // the apex is a corner of the face
      continue;
    }
    for (const brep::CoEdge& ce : loop.coedges) {
      if (ce.edge >= m.edges.size()) continue;
      const brep::Edge& e = m.edges[ce.edge];
      const brep::Curve* c = curve_of(m, e);
      if (c != nullptr && c->kind == brep::CurveKind::Circle &&
          std::fabs(dot(c->frame.z, s.frame.z)) > 1.0 - 1e-12) {
        lo = std::min(lo, c->params[0]);
        hi = std::max(hi, c->params[0]);
        continue;
      }
      std::vector<Vec3> points;
      if (!brep::edge_polyline(m, e, kChord, points)) continue;
      for (const Vec3& p : points) {
        const double r = std::fabs(r0 + dot(p - s.frame.origin, s.frame.z) * rise);
        lo = std::min(lo, r);
        hi = std::max(hi, r);
      }
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Face_22]] - `references` [EXTRACTED]
- [[Model_20]] - `references` [EXTRACTED]
- [[Surface_17]] - `references` [EXTRACTED]
- [[curve_of()]] - `calls` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]
- [[surface_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_290