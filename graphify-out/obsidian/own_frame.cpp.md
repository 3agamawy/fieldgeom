---
source_file: "src/core/own_frame.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# own_frame.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/core/own_frame.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/own_frame.cpp) · 125 lines

Recent commits:

- 2026-12-07 · `70e0d8966` · The fingerprint of a design: one formula straight from the graph, and a code

Opening comment:

```cpp
// Units: millimetres.
```

> [!abstract]- Full source (125 lines)
> ```cpp
> // Units: millimetres.
> #include "fieldgeom/core/own_frame.h"
>
> #include <algorithm>
> #include <array>
> #include <cmath>
> #include <map>
>
> #include "fieldgeom/core/sha256.h"
>
> namespace fg {
> namespace {
>
> constexpr double kStep = kFingerprintStep;
>
> using Key = std::array<std::int64_t, 3>;
> std::int64_t steps(double v) { return std::llround(v / kStep); }
>
> // Puts the pointers that `key` cannot tell apart together and returns the smallest group. Equally
> // small: the one with the largest key. Short ones do not count, because a short pointer gives a
> // direction badly. What is short comes down until there is a group.
> template <class KeyOf, class SizeOf>
> std::vector<Vec3> smallest_group(const OwnVectors& own, const KeyOf& key, const SizeOf& size) {
>   for (const double limit :
>        {0.19371 * own.reach, 0.019371 * own.reach, 0.0019371 * own.reach, kStep}) {
>     std::map<Key, std::vector<Vec3>> groups;
>     for (const Pointer& p : own.pointers) {
>       if (size(p.v) >= limit) groups[key(p)].push_back(p.v);
>     }
>     const std::vector<Vec3>* best = nullptr;
>     for (const auto& [k, group] : groups) {
>       if (best == nullptr || group.size() <= best->size()) best = &group;
>     }
>     if (best != nullptr) return *best;
>   }
>   return {};
> }
>
> }  // namespace
>
> std::uint64_t mixed(std::uint64_t h, std::uint64_t v) {
>   h = (h ^ v) * 0x9E3779B97F4A7C15ULL;
>   return h ^ (h >> 29);
> }
>
> void set_origin(OwnVectors& o, std::span<const Vec3> points, double radius) {
>   for (const Vec3& p : points) o.origin = o.origin + p / static_cast<double>(points.size());
>   o.reach = radius;
>   for (const Vec3& p : points) o.reach = std::max(o.reach, norm(p - o.origin));
>   if (!(o.reach > 0.0)) o.reach = 1.0;
>   for (Pointer& p : o.pointers) p.v = o.reach * p.v;
>   for (const Vec3& p : points) o.pointers.push_back({0, p - o.origin});
> }
>
> Frame3 own_frame(const OwnVectors& own,
>                  const std::function<std::uint64_t(const Frame3&)>& seen_from) {
>   struct Seen {
>     std::size_t times = 0;
>     Frame3 frame;
>   };
>   std::map<std::uint64_t, Seen> seen;
>   const auto offer = [&](Vec3 a, Vec3 b) {
>     Frame3 f;
>     f.origin = own.origin;
>     f.z = a / norm(a);
>     for (int round = 0; round < 2; ++round) {  // twice: the second time takes the rounding out
>       b = b - dot(b, f.z) * f.z;
>       b = b / norm(b);
>     }
>     f.x = b;
>     f.y = cross(f.z, f.x);
>     Seen& s = seen[seen_from(f)];
>     if (s.times++ == 0) s.frame = f;
>   };
>   const auto spare = [&](Vec3 a) {
>     for (const Vec3& v : own.spare) {
>       if (norm(cross(a, v)) > 0.5 * norm(a)) return v;
>     }
>     return any_perpendicular(a / norm(a));
>   };
>   const std::vector<Vec3> first = smallest_group(
>       own,
>       [](const Pointer& p) {
>         return Key{p.tag, steps(norm(p.v)), 0};
>       },
>       [](Vec3 v) { return norm(v); });
>   for (const Vec3& a : first) {
>     const Vec3 axis = a / norm(a);
>     const std::vector<Vec3> second = smallest_group(
>         own,
>         [&](const Pointer& p) {
>           return Key{p.tag, steps(norm(p.v)), steps(dot(p.v, axis))};
>         },
>         [&](Vec3 v) { return norm(cross(v, axis)); });
>     for (const Vec3& b : second) offer(a, b);
>     if (second.empty()) offer(a, spare(a));  // everything is round about this axis
>   }
>   if (first.empty()) {  // a ball
>     const Vec3 a = own.spare.empty() ? Vec3{0.0, 0.0, 1.0} : own.spare.front();
>     offer(a, spare(a));
>   }
>   // What most of the frames see: rounding can put a number on the other side of a step in one of
>   // them, but hardly in most.
>   const Seen* best = nullptr;
>   for (const auto& [hash, s] : seen) {
>     if (best == nullptr || s.times > best->times) best = &s;
>   }
>   return best->frame;
> }
>
> std::string fingerprint_code(std::string prefix, std::span<const std::int64_t> numbers) {
>   Sha256 hash;
>   for (const std::int64_t v : numbers) {
>     std::array<std::uint8_t, 8> bytes{};
>     for (std::size_t i = 0; i < 8; ++i) {
>       bytes[i] = static_cast<std::uint8_t>(static_cast<std::uint64_t>(v) >> (8 * i));
>     }
>     hash.update(bytes);
>   }
>   const std::string hex = to_hex(hash.finish());
>   for (std::size_t i = 0; i < 32; i += 8) prefix += "-" + hex.substr(i, 8);
>   return prefix;
> }
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[Array_12]] - `imports` [EXTRACTED]
- [[Key_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[fingerprint_code()]] - `contains` [EXTRACTED]
- [[map_14]] - `imports` [EXTRACTED]
- [[mixed()]] - `contains` [EXTRACTED]
- [[own_frame()]] - `contains` [EXTRACTED]
- [[own_frame.h]] - `imports` [EXTRACTED]
- [[set_origin()]] - `contains` [EXTRACTED]
- [[sha256.h]] - `imports` [EXTRACTED]
- [[smallest_group()]] - `contains` [EXTRACTED]
- [[steps()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225