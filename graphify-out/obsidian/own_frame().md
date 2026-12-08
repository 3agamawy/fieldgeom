---
source_file: "src/core/own_frame.cpp"
type: "code"
community: "Community 155"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# own_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[own_frame.cpp]] · [src/core/own_frame.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/own_frame.cpp:55)

```cpp
Frame3 own_frame(const OwnVectors& own,
                 const std::function<std::uint64_t(const Frame3&)>& seen_from) {
  struct Seen {
    std::size_t times = 0;
    Frame3 frame;
  };
  std::map<std::uint64_t, Seen> seen;
  const auto offer = [&](Vec3 a, Vec3 b) {
    Frame3 f;
    f.origin = own.origin;
    f.z = a / norm(a);
    for (int round = 0; round < 2; ++round) {  // twice: the second time takes the rounding out
      b = b - dot(b, f.z) * f.z;
      b = b / norm(b);
    }
    f.x = b;
    f.y = cross(f.z, f.x);
    Seen& s = seen[seen_from(f)];
    if (s.times++ == 0) s.frame = f;
  };
  const auto spare = [&](Vec3 a) {
    for (const Vec3& v : own.spare) {
      if (norm(cross(a, v)) > 0.5 * norm(a)) return v;
    }
    return any_perpendicular(a / norm(a));
  };
  const std::vector<Vec3> first = smallest_group(
      own,
      [](const Pointer& p) {
        return Key{p.tag, steps(norm(p.v)), 0};
      },
      [](Vec3 v) { return norm(v); });
  for (const Vec3& a : first) {
    const Vec3 axis = a / norm(a);
    const std::vector<Vec3> second = smallest_group(
        own,
        [&](const Pointer& p) {
          return Key{p.tag, steps(norm(p.v)), steps(dot(p.v, axis))};
        },
        [&](Vec3 v) { return norm(cross(v, axis)); });
    for (const Vec3& b : second) offer(a, b);
    if (second.empty()) offer(a, spare(a));  // everything is round about this axis
  }
  if (first.empty()) {  // a ball
    const Vec3 a = own.spare.empty() ? Vec3{0.0, 0.0, 1.0} : own.spare.front();
    offer(a, spare(a));
  }
  // What most of the frames see: rounding can put a number on the other side of a step in one of
  // them, but hardly in most.
  const Seen* best = nullptr;
  for (const auto& [hash, s] : seen) {
    if (best == nullptr || s.times > best->times) best = &s;
  }
  return best->frame;
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[OwnVectors]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[cross()_1]] - `calls` [INFERRED]
- [[dot()_1]] - `calls` [INFERRED]
- [[fingerprint()_1]] - `calls` [INFERRED]
- [[fingerprint()]] - `calls` [INFERRED]
- [[function_2]] - `references` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[own_frame.cpp]] - `contains` [EXTRACTED]
- [[smallest_group()]] - `calls` [EXTRACTED]
- [[steps()]] - `calls` [EXTRACTED]
- [[uint64_t_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155