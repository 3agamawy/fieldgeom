---
source_file: "src/scan/compare.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# compare.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/scan/compare.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/scan/compare.cpp) · 215 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (215 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/scan/compare.h"
>
> #include <algorithm>
> #include <cmath>
> #include <map>
> #include <optional>
> #include <unordered_map>
> #include <vector>
>
> namespace fg::scan {
>
> ReadOut read_out(std::span<const eval::Sample> samples) {
>   ReadOut out;
>   out.samples = samples.size();
>   double sum = 0.0;
>   for (std::size_t i = 0; i < samples.size(); ++i) {
>     const eval::Sample& s = samples[i];
>     const bool sound = std::isfinite(s.value) && std::isfinite(s.error_bound);
>     if (s.status == eval::Status::Certified && sound) {
>       ++out.certified;
>       sum += std::abs(s.value);
>       out.most_out = std::max(out.most_out, s.value);
>       out.most_in = std::min(out.most_in, s.value);
>       out.widest_bound = std::max(out.widest_bound, s.error_bound);
>       if (out.worst == kNone || std::abs(s.value) > std::abs(samples[out.worst].value)) {
>         out.worst = i;
>       }
>     } else if (s.status == eval::Status::BoundOnly && sound) {
>       ++out.bound_only;
>       const double least = std::abs(s.value) - s.error_bound;
>       if (least > out.at_least) {
>         out.at_least = least;
>         out.farthest = i;
>       }
>     } else {
>       ++out.unknown;
>     }
>   }
>   if (out.certified > 0) out.mean_size = sum / static_cast<double>(out.certified);
>   return out;
> }
>
> // The nearest point of a triangle, by the regions of its plane (Ericson, Real-Time Collision
> // Detection, 5.1.5: a corner, a side or the inside).
> double distance_to_triangle(const Vec3& p, const Vec3& a, const Vec3& b, const Vec3& c) {
>   const Vec3 ab = b - a;
>   const Vec3 ac = c - a;
>   const Vec3 ap = p - a;
>   const double d1 = dot(ab, ap);
>   const double d2 = dot(ac, ap);
>   if (d1 <= 0.0 && d2 <= 0.0) return norm(ap);
>   const Vec3 bp = p - b;
>   const double d3 = dot(ab, bp);
>   const double d4 = dot(ac, bp);
>   if (d3 >= 0.0 && d4 <= d3) return norm(bp);
>   const double vc = d1 * d4 - d3 * d2;
>   if (vc <= 0.0 && d1 >= 0.0 && d3 <= 0.0) {
>     const double v = d1 / (d1 - d3);
>     return norm(ap - v * ab);
>   }
>   const Vec3 cp = p - c;
>   const double d5 = dot(ab, cp);
>   const double d6 = dot(ac, cp);
>   if (d6 >= 0.0 && d5 <= d6) return norm(cp);
>   const double vb = d5 * d2 - d1 * d6;
>   if (vb <= 0.0 && d2 >= 0.0 && d6 <= 0.0) {
>     const double w = d2 / (d2 - d6);
>     return norm(ap - w * ac);
>   }
>   const double va = d3 * d6 - d5 * d4;
>   if (va <= 0.0 && (d4 - d3) >= 0.0 && (d5 - d6) >= 0.0) {
>     const double w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
>     return norm(bp - w * (c - b));
>   }
>   const double sum = va + vb + vc;
>   if (!(sum > 0.0)) {
>     // A triangle with no area: the nearest of its sides.
>     const auto side = [&](const Vec3& s, const Vec3& e) {
>       const Vec3 d = e - s;
>       const double l2 = dot(d, d);
>       const double t = l2 > 0.0 ? std::clamp(dot(p - s, d) / l2, 0.0, 1.0) : 0.0;
>       return norm(p - s - t * d);
>     };
>     return std::min({side(a, b), side(b, c), side(c, a)});
>   }
>   const double v = vb / sum;
>   const double w = vc / sum;
>   return norm(ap - v * ab - w * ac);
> }
>
> namespace {
>
> // Triangles by the cells of a grid that their boxes, grown by the reach, touch.
> class Grid {
>  public:
>   Grid(const io::TriangleMesh& mesh, double reach) : mesh_(mesh), reach_(reach) {
>     const std::size_t count = mesh.triangles.size() / 3;
>     Vec3 lo = mesh.points.front();
>     Vec3 hi = lo;
>     double longest = 0.0;
>     for (const Vec3& p : mesh.points) {
>       lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)};
>       hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
>     }
>     for (std::size_t t = 0; t < count; ++t) {
>       const Vec3& a = mesh.points[mesh.triangles[3 * t]];
>       const Vec3& b = mesh.points[mesh.triangles[3 * t + 1]];
>       const Vec3& c = mesh.points[mesh.triangles[3 * t + 2]];
>       longest = std::max({longest, norm(b - a), norm(c - b), norm(a - c)});
>     }
>     // A cell no smaller than the reach, and no smaller than what keeps the grid at a few cells a
>     // triangle: a cell far smaller than the triangles would list each of them many times.
>     const double whole = norm(hi - lo);
>     side_ = std::max({reach, 0.5 * longest, whole / 512.0, 1e-12});
>     for (std::size_t t = 0; t < count; ++t) {
>       const Vec3& a = mesh.points[mesh.triangles[3 * t]];
>       const Vec3& b = mesh.points[mesh.triangles[3 * t + 1]];
>       const Vec3& c = mesh.points[mesh.triangles[3 * t + 2]];
>       const Vec3 tl{std::min({a.x, b.x, c.x}) - reach, std::min({a.y, b.y, c.y}) - reach,
>                     std::min({a.z, b.z, c.z}) - reach};
>       const Vec3 th{std::max({a.x, b.x, c.x}) + reach, std::max({a.y, b.y, c.y}) + reach,
>                     std::max({a.z, b.z, c.z}) + reach};
>       for (std::int64_t i = cell(tl.x); i <= cell(th.x); ++i) {
>         for (std::int64_t j = cell(tl.y); j <= cell(th.y); ++j) {
>           for (std::int64_t k = cell(tl.z); k <= cell(th.z); ++k) {
>             cells_[key(i, j, k)].push_back(static_cast<std::uint32_t>(t));
>           }
>         }
>       }
>     }
>   }
>
>   // True when a triangle is within the reach of p. With `normal`, the normal of the part at p,
>   // only a triangle that lies along the surface there counts: one whose plane is within 60
>   // degrees of the part's. Which way round the scan winds its triangles does not matter.
>   bool reaches(const Vec3& p, const Vec3* normal = nullptr) const {
>     const auto found = cells_.find(key(cell(p.x), cell(p.y), cell(p.z)));
>     if (found == cells_.end()) return false;
>     for (const std::uint32_t t : found->second) {
>       const Vec3& a = mesh_.points[mesh_.triangles[3 * t]];
>       const Vec3& b = mesh_.points[mesh_.triangles[3 * t + 1]];
>       const Vec3& c = mesh_.points[mesh_.triangles[3 * t + 2]];
>       if (!(distance_to_triangle(p, a, b, c) <= reach_)) continue;
>       if (normal == nullptr) return true;
>       const Vec3 plane = cross(b - a, c - a);
>       const double size = norm(plane) * norm(*normal);
>       if (size > 0.0 && std::abs(dot(plane, *normal)) >= 0.5 * size) return true;
>     }
>     return false;
>   }
>
>  private:
>   std::int64_t cell(double v) const { return static_cast<std::int64_t>(std::floor(v / side_)); }
>   static std::uint64_t key(std::int64_t i, std::int64_t j, std::int64_t k) {
>     const auto part = [](std::int64_t v) {
>       return static_cast<std::uint64_t>(v + (std::int64_t{1} << 20)) &
>              ((std::uint64_t{1} << 21) - 1);
>     };
>     return (part(i) << 42) | (part(j) << 21) | part(k);
>   }
>
>   const io::TriangleMesh& mesh_;
>   double reach_;
>   double side_ = 1.0;
>   std::unordered_map<std::uint64_t, std::vector<std::uint32_t>> cells_;
> };
>
> }  // namespace
>
> Coverage coverage(std::span<const Vec3> points, std::span<const PatchId> faces,
>                   const io::TriangleMesh& scan, double reach, std::span<const Vec3> normals) {
>   Coverage out;
>   out.reach = reach;
>   if (!(reach > 0.0) || !std::isfinite(reach)) {
>     out.note = "the reach must be above 0";
>     return out;
>   }
>   if (points.size() != faces.size()) {
>     out.note = "every point needs its face";
>     return out;
>   }
>   if (!normals.empty() && normals.size() != points.size()) {
>     out.note = "every point needs its normal, or none has one";
>     return out;
>   }
>   for (const std::uint32_t corner : scan.triangles) {
>     if (corner >= scan.points.size()) {
>       out.note = "the scan names a corner it does not have";
>       return out;
>     }
>   }
>   std::map<std::uint64_t, FaceCover> by_face;  // in the order of the bits
>   const bool empty = scan.points.empty() || scan.triangles.size() < 3;
>   std::optional<Grid> grid;
>   if (!empty) grid.emplace(scan, reach);
>   for (std::size_t i = 0; i < points.size(); ++i) {
>     FaceCover& f = by_face[faces[i].bits];
>     f.face = faces[i];
>     ++f.points;
>     if (grid.has_value() && grid->reaches(points[i], normals.empty() ? nullptr : &normals[i])) {
>       ++f.covered;
>     }
>   }
>   out.faces.reserve(by_face.size());
>   for (const auto& [bits, f] : by_face) {
>     out.faces.push_back(f);
>     out.points += f.points;
>     out.covered += f.covered;
>     out.flagged += f.flagged() ? 1 : 0;
>   }
>   return out;
> }
>
> }  // namespace fg::scan
> ```
<!-- context:end -->

## Connections
- [[Grid]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compare.h]] - `imports` [EXTRACTED]
- [[coverage()_1]] - `contains` [EXTRACTED]
- [[distance_to_triangle()]] - `contains` [EXTRACTED]
- [[map_20]] - `imports` [EXTRACTED]
- [[optional_5]] - `imports` [EXTRACTED]
- [[read_out()]] - `contains` [EXTRACTED]
- [[unordered_map_8]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225