---
source_file: "src/io/stl.cpp"
type: "code"
community: "Community 104"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# stl.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/io/stl.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/stl.cpp) · 160 lines

Recent commits:

- 2026-12-08 · `0845ddc94` · io: read STL scans, text and binary

> [!abstract]- Full source (160 lines)
> ```cpp
> #include "fieldgeom/io/stl.h"
>
> #include <algorithm>
> #include <array>
> #include <charconv>
> #include <cmath>
> #include <cstring>
> #include <map>
> #include <utility>
>
> namespace fg::io {
> namespace {
>
> class Corners {
>  public:
>   explicit Corners(TriangleMesh& mesh) : mesh_(mesh) {}
>   std::uint32_t add(const Vec3& p) {
>     const auto [it, fresh] =
>         seen_.try_emplace({p.x, p.y, p.z}, static_cast<std::uint32_t>(mesh_.points.size()));
>     if (fresh) mesh_.points.push_back(p);
>     return it->second;
>   }
>
>  private:
>   TriangleMesh& mesh_;
>   std::map<std::array<double, 3>, std::uint32_t> seen_;
> };
>
> void triangle(TriangleMesh& mesh, Corners& corners, const Vec3 (&p)[3]) {
>   const std::uint32_t c[3] = {corners.add(p[0]), corners.add(p[1]), corners.add(p[2])};
>   if (c[0] != c[1] && c[1] != c[2] && c[2] != c[0]) {
>     mesh.triangles.insert(mesh.triangles.end(), {c[0], c[1], c[2]});
>   }
> }
>
> bool finite(const Vec3& p) {
>   return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
> }
>
> bool read_binary(std::string_view bytes, std::size_t count, TriangleMesh& out, std::string& why) {
>   Corners corners(out);
>   for (std::size_t i = 0; i < count; ++i) {
>     float v[9];
>     for (std::size_t k = 0; k < 9; ++k) {
>       std::uint32_t bits = 0;
>       for (std::size_t b = 0; b < 4; ++b) {
>         const auto byte = static_cast<unsigned char>(bytes[84 + 50 * i + 12 + 4 * k + b]);
>         bits |= static_cast<std::uint32_t>(byte) << (8 * b);
>       }
>       std::memcpy(&v[k], &bits, 4);
>     }
>     const Vec3 p[3] = {{v[0], v[1], v[2]}, {v[3], v[4], v[5]}, {v[6], v[7], v[8]}};
>     if (!finite(p[0]) || !finite(p[1]) || !finite(p[2])) {
>       why = "triangle " + std::to_string(i + 1) + " has a corner that is not a number";
>       return false;
>     }
>     triangle(out, corners, p);
>   }
>   return true;
> }
>
> bool read_text(std::string_view bytes, TriangleMesh& out, std::string& why) {
>   Corners corners(out);
>   Vec3 p[3];
>   int have = 0;
>   std::size_t at = 0;
>   const auto word = [&]() {
>     while (at < bytes.size() && static_cast<unsigned char>(bytes[at]) <= ' ') ++at;
>     const std::size_t from = at;
>     while (at < bytes.size() && static_cast<unsigned char>(bytes[at]) > ' ') ++at;
>     return bytes.substr(from, at - from);
>   };
>   bool ended = false;
>   for (std::string_view w = word(); !w.empty(); w = word()) {
>     if (w == "endsolid") ended = true;
>     if (w == "facet") have = 0;
>     if (w != "vertex") continue;
>     double v[3] = {};
>     for (double& x : v) {
>       std::string_view n = word();
>       if (!n.empty() && n[0] == '+') n.remove_prefix(1);
>       const auto [end, error] = std::from_chars(n.data(), n.data() + n.size(), x);
>       if (error != std::errc() || end != n.data() + n.size() || !std::isfinite(x)) {
>         why = "a corner is not three numbers";
>         return false;
>       }
>     }
>     if (have == 3) {
>       why = "a facet has more than three corners";
>       return false;
>     }
>     p[have++] = {v[0], v[1], v[2]};
>     if (have == 3) triangle(out, corners, p);
>   }
>   if (!ended) why = "the file is cut short";
>   return ended;
> }
>
> }  // namespace
>
> bool read_stl(std::string_view bytes, TriangleMesh& out, std::string& why) {
>   out = {};
>   // A binary file says how many triangles it has, and its size must fit. Some start with "solid"
>   // too, so the size is asked first.
>   std::uint64_t count = 0;
>   if (bytes.size() >= 84) {
>     for (std::size_t b = 0; b < 4; ++b) {
>       count |= static_cast<std::uint64_t>(static_cast<unsigned char>(bytes[80 + b])) << (8 * b);
>     }
>   }
>   bool ok = false;
>   if (bytes.size() >= 84 && bytes.size() >= 84 + 50 * count &&
>       (bytes.size() == 84 + 50 * count || bytes.substr(0, 5) != "solid")) {
>     ok = read_binary(bytes, static_cast<std::size_t>(count), out, why);
>   } else if (bytes.substr(0, 5) == "solid") {
>     ok = read_text(bytes, out, why);
>   } else {
>     why = bytes.size() >= 84 ? "the file is cut short" : "it is not an STL file";
>   }
>   if (ok && out.triangles.empty()) {
>     why = "it holds no triangles";
>     ok = false;
>   }
>   if (!ok) out = {};
>   return ok;
> }
>
> void refine(TriangleMesh& mesh, double longest, std::size_t most) {
>   if (!(longest > 0.0)) return;
>   std::map<std::pair<std::uint32_t, std::uint32_t>, std::uint32_t> halves;
>   for (std::size_t i = 0; i < mesh.triangles.size() && mesh.triangles.size() / 3 < most;) {
>     std::uint32_t c[3] = {mesh.triangles[i], mesh.triangles[i + 1], mesh.triangles[i + 2]};
>     int side = 0;
>     double far = -1.0;
>     for (int k = 0; k < 3; ++k) {
>       const double len = norm(mesh.points[c[(k + 1) % 3]] - mesh.points[c[k]]);
>       if (len > far) {
>         far = len;
>         side = k;
>       }
>     }
>     if (!(far > longest)) {
>       i += 3;
>       continue;
>     }
>     const std::uint32_t a = c[side];
>     const std::uint32_t b = c[(side + 1) % 3];
>     const std::uint32_t o = c[(side + 2) % 3];
>     const auto [it, fresh] =
>         halves.try_emplace(std::minmax(a, b), static_cast<std::uint32_t>(mesh.points.size()));
>     if (fresh) mesh.points.push_back(0.5 * (mesh.points[a] + mesh.points[b]));
>     const std::uint32_t m = it->second;
>     mesh.triangles[i] = a;
>     mesh.triangles[i + 1] = m;
>     mesh.triangles[i + 2] = o;
>     mesh.triangles.insert(mesh.triangles.end(), {m, b, o});
>   }
> }
>
> }  // namespace fg::io
> ```
<!-- context:end -->

## Connections
- [[Array_12]] - `imports` [EXTRACTED]
- [[Corners_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[finite()]] - `contains` [EXTRACTED]
- [[map_13]] - `imports` [EXTRACTED]
- [[read_binary()]] - `contains` [EXTRACTED]
- [[read_stl()]] - `contains` [EXTRACTED]
- [[read_text()]] - `contains` [EXTRACTED]
- [[refine()]] - `contains` [EXTRACTED]
- [[stl.h]] - `imports` [EXTRACTED]
- [[triangle()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104