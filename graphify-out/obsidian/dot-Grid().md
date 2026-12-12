---
source_file: "src/scan/compare.cpp"
type: "code"
community: "Community 396"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_396
---

# .Grid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compare.cpp]] · [src/scan/compare.cpp:97](vscode://file/C:/Users/3agamawy/fieldgeom/src/scan/compare.cpp:97)

```cpp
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
```
<!-- context:end -->

## Connections
- [[dot-cell()]] - `calls` [EXTRACTED]
- [[dot-key()_3]] - `calls` [EXTRACTED]
- [[Grid]] - `method` [EXTRACTED]
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_396