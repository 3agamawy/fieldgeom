---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L294"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# own_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:294](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:294)

```cpp
// The frame the part itself gives. A symmetric part gives several that see the same numbers, and
// any of those will do. Only right-handed frames are tried, so a mirrored part is another part.
Frame3 own_frame(const Model& m, const Own& own, Counter& counter) {
  struct Seen {
    std::size_t times = 0;
    Frame3 frame;
  };
  std::map<std::uint64_t, Seen> seen;
  Numbers numbers;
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
    std::uint64_t all = 0;
    for (const Face& face : m.faces) {
      counter.face(face, f, numbers);
      std::uint64_t h = 1;
      for (const std::int64_t v : numbers) h = mixed(h, static_cast<std::uint64_t>(v));
      all += mixed(h, 2);  // the order of the faces does not matter
    }
    Seen& s = seen[all];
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
- [[Counter]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Model_18]] - `references` [EXTRACTED]
- [[Own]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint()_1]] - `calls` [EXTRACTED]
- [[mixed()]] - `calls` [EXTRACTED]
- [[smallest_group()]] - `calls` [EXTRACTED]
- [[steps()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_41