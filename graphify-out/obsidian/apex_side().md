---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L290"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# apex_side()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:290](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:290)

```cpp
ApexSide apex_side(const Model& m, const FaceSet::Data& d,
                   const std::vector<std::uint32_t>& edge_of,
                   const std::vector<const char*>& edge_why, const Face& face, const SurfaceGeom& g,
                   const Vec3& apex) {
  const Frame3& f = g.frame;
  double turn = 0.0;
  double clear = kInf;
  int half = 0;  // +1: every loop lies on the side of the axis's direction, -1: on the other
  // One piece, as its control points times their weights and the weights. A piece that turns too
  // far about the axis, or whose control points come near the apex, is cut in two.
  struct Weighted {
    Vec3 xyz;
    double w = 1.0;
  };
  const auto angle = [&](const Vec3& p) {
    return std::atan2(dot(p - apex, f.y), dot(p - apex, f.x));
  };
  const std::function<bool(const std::vector<Weighted>&, int)> piece =
      [&](const std::vector<Weighted>& control, int depth) {
        std::vector<Vec3> points;
        for (const Weighted& c : control) {
          points.push_back(c.xyz / c.w);
        }
        Box3 box{points[0], points[0]};
        double size = 0.0;
        for (const Vec3& p : points) {
          box = hull(box, Box3{p, p});
          size = std::max(size, norm(p));
        }
        box = grown(box, 1e-12 * (1.0 + size));  // the control points are rounded
        const double first = angle(points.front());
        double lo = 0.0;
        double hi = 0.0;
        double last = 0.0;
        bool fits = box_distance(box, apex) > 0.0;
        for (const Vec3& p : points) {
          const Vec3 off = p - apex;
          fits = fits && hypot2(dot(off, f.x), dot(off, f.y)) > 1e-9 * (1.0 + norm(off));
          last = std::remainder(angle(p) - first, 2.0 * kPi);
          lo = std::min(lo, last);
          hi = std::max(hi, last);
        }
        if (fits && hi - lo < kPi - 0.1) {
          clear = std::min(clear, box_distance(box, apex));
          turn += last;
          return true;
        }
        if (depth >= 16) {
          return false;
        }
        // De Casteljau at the middle, on the weighted points.
        std::vector<Weighted> row = control;
        std::vector<Weighted> left{row.front()};
        std::vector<Weighted> right{row.back()};
        for (std::size_t n = row.size(); n > 1; --n) {
          for (std::size_t k = 0; k + 1 < n; ++k) {
            row[k].xyz = 0.5 * (row[k].xyz + row[k + 1].xyz);
            row[k].w = 0.5 * (row[k].w + row[k + 1].w);
          }
          left.push_back(row[0]);
          right.push_back(row[n - 2]);
        }
        std::reverse(right.begin(), right.end());
        return piece(left, depth + 1) && piece(right, depth + 1);
      };
  for (const Loop& loop : face.loops) {
    if (loop.coedges.empty() || loop.coedges[0].edge >= m.edges.size()) {
      return {};  // a loop of one vertex, as at an apex
    }
    const Edge& e0 = m.edges[loop.coedges[0].edge];
    const std::uint32_t start = loop.coedges[0].reversed ? e0.v1 : e0.v0;
    if (start >= m.vertices.size()) {
      return {};
    }
    const double h = dot(m.vertices[start].point - apex, f.z);
    const int here = h > 0.0 ? 1 : (h < 0.0 ? -1 : 0);
    if (here == 0 || (half != 0 && here != half)) {
      return {};
    }
    half = here;
```
*… 49 more lines: [src/brep/face_set_build.cpp:290-418](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:290)*
<!-- context:end -->

## Connections
- [[dot-run()_4]] - `calls` [EXTRACTED]
- [[ApexSide]] - `references` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[Face_7]] - `references` [EXTRACTED]
- [[Model_7]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[add_ellipse()]] - `calls` [INFERRED]
- [[box_distance()]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[end_of()_2]] - `calls` [INFERRED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[grown()_1]] - `calls` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[start_of()_1]] - `calls` [INFERRED]
- [[uint32_t_22]] - `references` [EXTRACTED]
- [[vector_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151