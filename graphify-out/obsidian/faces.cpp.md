---
source_file: "src/mesh/faces.cpp"
type: "code"
community: "Community 294"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# faces.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/mesh/faces.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp) · 242 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-08 · `a2c00703d` · mesh: cut triangles where one face runs smoothly into the next

Opening comment:

```cpp
// Where one face runs smoothly into the next there is no crease for the triangles to follow, and
// each of them got the face of the cell edge it came from. Here they are cut along the line where
// the nearest face changes. No point of the drawn surface moves.
```

> [!abstract]- Full source (242 lines)
> ```cpp
> // Where one face runs smoothly into the next there is no crease for the triangles to follow, and
> // each of them got the face of the cell edge it came from. Here they are cut along the line where
> // the nearest face changes. No point of the drawn surface moves.
> #include "faces.h"
>
> #include <algorithm>
> #include <array>
> #include <cmath>
> #include <map>
> #include <tuple>
> #include <utility>
>
> namespace fg::mesh {
> namespace {
>
> using Triangle = std::array<std::uint32_t, 3>;
> using Side = std::pair<std::uint32_t, std::uint32_t>;
>
> constexpr double kSmooth = 0.9;    // cosine: two faces this much alike run into each other
> constexpr double kInwards = 0.05;  // asked this far inside a triangle, not on a crease beside it
> constexpr int kHalvings = 12;
>
> class Cutter {
>  public:
>   Cutter(Surface& surface, const eval::Evaluator& evaluator, JobContext& job)
>       : s_(surface), evaluator_(evaluator), job_(job) {}
>
>   void run() {
>     const std::size_t count = s_.triangles.size() / 3;
>     place_of_.resize(s_.points.size());
>     std::map<std::tuple<double, double, double>, std::uint32_t> places;
>     std::vector<std::vector<std::uint32_t>> at;  // the corners of each place
>     for (std::uint32_t i = 0; i < s_.points.size(); ++i) {
>       const Vec3& p = s_.points[i];
>       const auto [it, fresh] =
>           places.try_emplace({p.x, p.y, p.z}, static_cast<std::uint32_t>(places_.size()));
>       if (fresh) {
>         places_.push_back(p);
>         at.emplace_back();
>       }
>       place_of_[i] = it->second;
>       at[it->second].push_back(i);
>     }
>     // Triangles that touch a place where two faces run into each other.
>     std::vector<char> smooth(places_.size(), 0);
>     for (std::size_t p = 0; p < at.size(); ++p) {
>       for (const std::uint32_t i : at[p]) {
>         for (const std::uint32_t j : at[p]) {
>           if (i < j && dot(s_.normals[i], s_.normals[j]) > kSmooth) smooth[p] = 1;
>         }
>       }
>     }
>     std::vector<std::uint32_t> near;
>     std::vector<Vec3> ask;
>     for (std::uint32_t t = 0; t < count; ++t) {
>       const Triangle c = corners(t);
>       if (smooth[c[0]] + smooth[c[1]] + smooth[c[2]] == 0) continue;
>       near.push_back(t);
>       for (const std::uint32_t k : c) ask.push_back(inwards(places_[k], t));
>     }
>     if (near.empty()) return;
>     std::vector<eval::Sample> said = eval(ask);
>     if (job_.cancelled()) return;
>     for (std::size_t p = 0; p < s_.patches.size(); ++p) {
>       index_.try_emplace(key(s_.patches[p]), static_cast<std::uint32_t>(p));
>     }
>     // The face at each corner, and the sides along which it changes.
>     labels_.resize(count);
>     struct Change {
>       Side side;
>       std::uint32_t triangle;
>       std::uint32_t face;  // at the side's first end
>       double lo = 0.0;
>       double hi = 1.0;
>     };
>     std::vector<Change> changes;
>     std::map<Side, std::uint32_t> change_of;
>     for (std::uint32_t t = 0; t < count; ++t) labels_[t].fill(own(t));
>     for (std::size_t i = 0; i < near.size(); ++i) {
>       for (std::size_t k = 0; k < 3; ++k) labels_[near[i]][k] = label(said[3 * i + k], near[i]);
>     }
>     for (const std::uint32_t t : near) {
>       const Triangle c = corners(t);
>       for (std::size_t k = 0; k < 3; ++k) {
>         const std::size_t next = (k + 1) % 3;
>         if (labels_[t][k] == labels_[t][next]) continue;
>         const bool ahead = c[k] < c[next];
>         const Side side = ahead ? Side{c[k], c[next]} : Side{c[next], c[k]};
>         const auto fresh = change_of.try_emplace(side, static_cast<std::uint32_t>(changes.size()));
>         if (fresh.second) changes.push_back({side, t, labels_[t][ahead ? k : next]});
>       }
>     }
>     for (int round = 0; round < kHalvings; ++round) {
>       ask.clear();
>       for (const Change& c : changes) ask.push_back(inwards(along(c.side, c.lo, c.hi), c.triangle));
>       said = eval(ask);
>       if (job_.cancelled()) return;
>       for (std::size_t i = 0; i < changes.size(); ++i) {
>         Change& c = changes[i];
>         const double mid = 0.5 * (c.lo + c.hi);
>         (label(said[i], c.triangle) == c.face ? c.lo : c.hi) = mid;
>       }
>     }
>     for (const Change& c : changes) {
>       split_[c.side] = static_cast<std::uint32_t>(places_.size());
>       places_.push_back(along(c.side, c.lo, c.hi));
>     }
>     write(static_cast<std::uint32_t>(count));
>   }
>
>  private:
>   using Key = std::tuple<std::uint64_t, std::uint32_t, std::uint32_t>;
>   static Key key(const eval::PatchId& p) { return {p.node(), p.face(), p.instance()}; }
>
>   Triangle corners(std::uint32_t t) const {
>     return {place_of_[s_.triangles[3 * t]], place_of_[s_.triangles[3 * t + 1]],
>             place_of_[s_.triangles[3 * t + 2]]};
>   }
>   std::uint32_t own(std::uint32_t t) const { return s_.patch[s_.triangles[3 * t]]; }
>   Vec3 along(const Side& side, double lo, double hi) const {
>     return places_[side.first] + 0.5 * (lo + hi) * (places_[side.second] - places_[side.first]);
>   }
>   Vec3 inwards(const Vec3& p, std::uint32_t t) const {
>     const Triangle c = corners(t);
>     return p + kInwards * ((places_[c[0]] + places_[c[1]] + places_[c[2]]) / 3.0 - p);
>   }
>
>   std::vector<eval::Sample> eval(const std::vector<Vec3>& points) const {
>     std::vector<eval::Sample> out(points.size());
>     eval::EvalOptions options;
>     options.within_mm = s_.tolerance;
>     const std::size_t batch = std::max<std::size_t>(evaluator_.batch(), 1);
>     for (std::size_t i = 0; i < points.size() && !job_.cancelled(); i += batch) {
>       const std::size_t n = std::min(batch, points.size() - i);
>       evaluator_.eval(std::span(points).subspan(i, n), options, std::span(out).subspan(i, n));
>     }
>     return out;
>   }
>
>   // The face a sample names, for a triangle: its own, unless the other one runs smoothly into it.
>   std::uint32_t label(const eval::Sample& s, std::uint32_t t) {
>     const auto it = index_.find(key(s.patch));
>     if (it == index_.end() || it->second == own(t)) return own(t);
>     const double length = norm(s.gradient);
>     double alike = -1.0;
>     for (std::uint32_t k = 0; k < 3; ++k) {
>       alike = std::max(alike, dot(s_.normals[s_.triangles[3 * t + k]], s.gradient));
>     }
>     return alike > kSmooth * length && length > 0.0 ? it->second : own(t);
>   }
>
>   void write(std::uint32_t count) {
>     // What is there already keeps its normals.
>     std::map<std::pair<std::uint32_t, std::uint32_t>, std::uint32_t> corner;
>     for (std::uint32_t i = 0; i < place_of_.size(); ++i) {
>       corner.try_emplace({place_of_[i], s_.patch[i]}, i);
>     }
>     const auto put = [&](std::uint32_t place, std::uint32_t face, const Vec3& normal) {
>       const auto [it, fresh] =
>           corner.try_emplace({place, face}, static_cast<std::uint32_t>(s_.points.size()));
>       if (fresh) {
>         s_.points.push_back(places_[place]);
>         s_.normals.push_back(normal);
>         s_.patch.push_back(face);
>       }
>       return it->second;
>     };
>     const auto middle = [&](std::uint32_t a, std::uint32_t b) {
>       const auto it = split_.find(a < b ? Side{a, b} : Side{b, a});
>       return it == split_.end() ? kNone : it->second;
>     };
>     std::vector<std::uint32_t> out;
>     out.reserve(s_.triangles.size());
>     const std::uint32_t sure = count - static_cast<std::uint32_t>(s_.suspect);
>     std::uint64_t suspect = 0;
>     for (std::uint32_t t = 0; t < count; ++t) {
>       const Triangle c = corners(t);
>       const Triangle face = labels_[t];
>       Vec3 normal[3];
>       for (std::uint32_t k = 0; k < 3; ++k) normal[k] = s_.normals[s_.triangles[3 * t + k]];
>       const Vec3 mean = normal[0] + normal[1] + normal[2];
>       const Vec3 flat = norm(mean) > 0.0 ? mean / norm(mean) : normal[0];
>       const std::size_t before = out.size();
>       const auto add = [&](std::uint32_t a, std::uint32_t b, std::uint32_t d, std::uint32_t f) {
>         for (const std::uint32_t place : {a, b, d}) {
>           Vec3 n = flat;
>           for (std::size_t k = 0; k < 3; ++k) {
>             if (c[k] == place) n = normal[k];
>           }
>           out.push_back(put(place, f, n));
>         }
>       };
>       const std::uint32_t m[3] = {middle(c[0], c[1]), middle(c[1], c[2]), middle(c[2], c[0])};
>       const int cuts = (m[0] != kNone) + (m[1] != kNone) + (m[2] != kNone);
>       if (cuts == 0) {
>         add(c[0], c[1], c[2], face[0]);
>       } else if (cuts == 1) {
>         const std::size_t k = m[0] != kNone ? 0 : m[1] != kNone ? 1 : 2;
>         const std::size_t next = (k + 1) % 3;
>         const std::size_t last = (k + 2) % 3;
>         add(c[k], m[k], c[last], face[k]);
>         add(m[k], c[next], c[last], face[next]);
>       } else if (cuts == 2) {
>         // Both cut sides meet at corner k.
>         const std::size_t k = m[1] == kNone ? 0 : m[2] == kNone ? 1 : 2;
>         const std::size_t next = (k + 1) % 3;
>         const std::size_t last = (k + 2) % 3;
>         add(c[k], m[k], m[last], face[k]);
>         add(m[k], c[next], c[last], face[next]);
>         add(m[k], c[last], m[last], face[next]);
>       } else {
>         const auto centre = static_cast<std::uint32_t>(places_.size());
>         places_.push_back((places_[m[0]] + places_[m[1]] + places_[m[2]]) / 3.0);
>         for (std::size_t k = 0; k < 3; ++k) {
>           add(centre, m[(k + 2) % 3], c[k], face[k]);
>           add(centre, c[k], m[k], face[k]);
>         }
>       }
>       if (t >= sure) suspect += (out.size() - before) / 3;
>     }
>     s_.triangles = std::move(out);
>     s_.suspect = suspect;
>   }
>
>   static constexpr std::uint32_t kNone = 0xffffffffU;
>   Surface& s_;
>   const eval::Evaluator& evaluator_;
>   JobContext& job_;
>   std::vector<Vec3> places_;             // different places, the cuts behind the corners
>   std::vector<std::uint32_t> place_of_;  // by corner
>   std::vector<Triangle> labels_;         // by triangle: the face at each of its corners
>   std::map<Key, std::uint32_t> index_;
>   std::map<Side, std::uint32_t> split_;
> };
>
> }  // namespace
>
> void cut_at_faces(Surface& surface, const eval::Evaluator& evaluator, JobContext& job) {
>   Cutter(surface, evaluator, job).run();
> }
>
> }  // namespace fg::mesh
> ```
<!-- context:end -->

## Connections
- [[Array_13]] - `imports` [EXTRACTED]
- [[Cutter]] - `contains` [EXTRACTED]
- [[Side_7]] - `contains` [EXTRACTED]
- [[Triangle_2]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cut_at_faces()]] - `contains` [EXTRACTED]
- [[faces.h]] - `imports` [EXTRACTED]
- [[map_16]] - `imports` [EXTRACTED]
- [[tuple_2]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294