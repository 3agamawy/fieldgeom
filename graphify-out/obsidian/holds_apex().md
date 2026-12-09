---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Community 55"
location: "L320"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_55
---

# holds_apex()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:320](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:320)

```cpp
// Does a cone face have its apex in it? Seen along the axis the face is a region of the plane
// with the apex in the middle, and the apex is inside when an odd number of the face's loops go
// around it an odd number of times. A face can hold its apex with no vertex or edge there. False
// when an edge cannot be followed: that edge is then counted as not measured.
bool holds_apex(const Model& m, const Face& face, const Surface& s, double chord_tolerance) {
  bool inside = false;
  std::vector<Vec3> pts;
  for (const Loop& loop : face.loops) {
    pts.clear();
    for (const CoEdge& ce : loop.coedges) {
      if (ce.edge >= m.edges.size()) return false;
      const auto first = static_cast<std::ptrdiff_t>(pts.size());
      if (!edge_polyline(m, m.edges[ce.edge], chord_tolerance, pts)) return false;
      if (ce.reversed) std::reverse(pts.begin() + first, pts.end());
    }
    double turn = 0.0;
    for (std::size_t i = 0; i < pts.size(); ++i) {
      const Vec3 a = to_local(s.frame, pts[i]);
      const Vec3 b = to_local(s.frame, pts[(i + 1) % pts.size()]);
      turn += std::atan2(a.x * b.y - a.y * b.x, a.x * b.x + a.y * b.y);
    }
    if (std::lround(turn / (2.0 * kPi)) % 2 != 0) inside = !inside;
  }
  return inside;
}
```
<!-- context:end -->

## Connections
- [[F5 a cone face that holds its apex with no vertex or edge there reaches the apex]] - `rationale_for` [INFERRED]
- [[Face_29]] - `references` [EXTRACTED]
- [[Model_27]] - `references` [EXTRACTED]
- [[Surface_21]] - `references` [EXTRACTED]
- [[edge_polyline()]] - `calls` [EXTRACTED]
- [[reach_of()_1]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]
- [[to_local_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_55