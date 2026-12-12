---
source_file: "src/scan/compare.cpp"
type: "code"
community: "Community 396"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_396
---

# Grid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compare.cpp]] · [src/scan/compare.cpp:95](vscode://file/C:/Users/3agamawy/fieldgeom/src/scan/compare.cpp:95)

```cpp
// Triangles by the cells of a grid that their boxes, grown by the reach, touch.
class Grid {
 public:
  Grid(const io::TriangleMesh& mesh, double reach) : mesh_(mesh), reach_(reach) {
    const std::size_t count = mesh.triangles.size() / 3;
    Vec3 lo = mesh.points.front();
    Vec3 hi = lo;
    double longest = 0.0;
    for (const Vec3& p : mesh.points) {
      lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)};
      hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
    }
    for (std::size_t t = 0; t < count; ++t) {
      const Vec3& a = mesh.points[mesh.triangles[3 * t]];
      const Vec3& b = mesh.points[mesh.triangles[3 * t + 1]];
      const Vec3& c = mesh.points[mesh.triangles[3 * t + 2]];
      longest = std::max({longest, norm(b - a), norm(c - b), norm(a - c)});
    }
    // A cell no smaller than the reach, and no smaller than what keeps the grid at a few cells a
    // triangle: a cell far smaller than the triangles would list each of them many times.
    const double whole = norm(hi - lo);
    side_ = std::max({reach, 0.5 * longest, whole / 512.0, 1e-12});
    for (std::size_t t = 0; t < count; ++t) {
      const Vec3& a = mesh.points[mesh.triangles[3 * t]];
      const Vec3& b = mesh.points[mesh.triangles[3 * t + 1]];
      const Vec3& c = mesh.points[mesh.triangles[3 * t + 2]];
      const Vec3 tl{std::min({a.x, b.x, c.x}) - reach, std::min({a.y, b.y, c.y}) - reach,
                    std::min({a.z, b.z, c.z}) - reach};
      const Vec3 th{std::max({a.x, b.x, c.x}) + reach, std::max({a.y, b.y, c.y}) + reach,
                    std::max({a.z, b.z, c.z}) + reach};
      for (std::int64_t i = cell(tl.x); i <= cell(th.x); ++i) {
        for (std::int64_t j = cell(tl.y); j <= cell(th.y); ++j) {
          for (std::int64_t k = cell(tl.z); k <= cell(th.z); ++k) {
            cells_[key(i, j, k)].push_back(static_cast<std::uint32_t>(t));
          }
        }
      }
    }
  }

  // True when a triangle is within the reach of p. With `normal`, the normal of the part at p,
  // only a triangle that lies along the surface there counts: one whose plane is within 60
  // degrees of the part's. Which way round the scan winds its triangles does not matter.
  bool reaches(const Vec3& p, const Vec3* normal = nullptr) const {
    const auto found = cells_.find(key(cell(p.x), cell(p.y), cell(p.z)));
    if (found == cells_.end()) return false;
    for (const std::uint32_t t : found->second) {
      const Vec3& a = mesh_.points[mesh_.triangles[3 * t]];
      const Vec3& b = mesh_.points[mesh_.triangles[3 * t + 1]];
      const Vec3& c = mesh_.points[mesh_.triangles[3 * t + 2]];
      if (!(distance_to_triangle(p, a, b, c) <= reach_)) continue;
      if (normal == nullptr) return true;
      const Vec3 plane = cross(b - a, c - a);
      const double size = norm(plane) * norm(*normal);
      if (size > 0.0 && std::abs(dot(plane, *normal)) >= 0.5 * size) return true;
    }
    return false;
  }

 private:
  std::int64_t cell(double v) const { return static_cast<std::int64_t>(std::floor(v / side_)); }
  static std::uint64_t key(std::int64_t i, std::int64_t j, std::int64_t k) {
    const auto part = [](std::int64_t v) {
      return static_cast<std::uint64_t>(v + (std::int64_t{1} << 20)) &
             ((std::uint64_t{1} << 21) - 1);
    };
    return (part(i) << 42) | (part(j) << 21) | part(k);
  }

  const io::TriangleMesh& mesh_;
  double reach_;
  double side_ = 1.0;
  std::unordered_map<std::uint64_t, std::vector<std::uint32_t>> cells_;
};
```
<!-- context:end -->

## Connections
- [[dot-Grid()]] - `method` [EXTRACTED]
- [[dot-cell()]] - `method` [EXTRACTED]
- [[dot-key()_3]] - `method` [EXTRACTED]
- [[dot-reaches()]] - `method` [EXTRACTED]
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[cells__2]] - `defines` [EXTRACTED]
- [[compare.cpp]] - `contains` [EXTRACTED]
- [[reach__1]] - `defines` [EXTRACTED]
- [[side_]] - `defines` [EXTRACTED]
- [[uint32_t_81]] - `references` [EXTRACTED]
- [[uint64_t_52]] - `references` [EXTRACTED]
- [[unordered_map_5]] - `references` [EXTRACTED]
- [[vector_124]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_396