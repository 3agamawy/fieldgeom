---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 116"
location: "L264"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# boundary_corners()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:264](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:264)

```cpp
// The corners of the box of those points.
std::vector<Vec3> boundary_corners(const Model& m, const Face& face) {
  const std::vector<Vec3> points = boundary_points(m, face);
  if (points.empty()) {
    return {};
  }
  Box3 box{points[0], points[0]};
  for (const Vec3& p : points) {
    box = hull(box, Box3{p, p});
  }
  // Between two samples an edge may reach a little farther.
  const double more = 0.02 * norm(box.hi - box.lo) + 1e-6;
  std::vector<Vec3> out;
  for (int k = 0; k < 8; ++k) {
    out.push_back({(k & 1) != 0 ? box.hi.x + more : box.lo.x - more,
                   (k & 2) != 0 ? box.hi.y + more : box.lo.y - more,
                   (k & 4) != 0 ? box.hi.z + more : box.lo.z - more});
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Face_3]] - `references` [EXTRACTED]
- [[Model_3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[boundary_points()]] - `calls` [EXTRACTED]
- [[from_extrusion()]] - `calls` [EXTRACTED]
- [[from_revolution()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[vector_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116