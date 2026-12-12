---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 131"
location: "L290"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# from_axis()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:290](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:290)

```cpp
// How far from the axis of a round leaf. The two directions across the axis are taken from the
// axis alone, and are the same for an axis and for its opposite. Never the leaf's own x and y: a
// round leaf has no angle to count from, and its text must not hold one (step #4).
std::string from_axis(const Frame3& f) {
  const Vec3 z = either_way(f.z);
  Vec3 a = any_perpendicular(z);
  Vec3 b = cross(z, a);
  const std::array<Vec3, 3> axes{Vec3{1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, 0, 1}};
  for (std::size_t i = 0; i < 3; ++i) {
    if (norm(cross(f.z, axes[i])) > 1e-12) continue;
    a = axes[i == 0 ? 1 : 0];
    b = axes[i == 2 ? 1 : 2];
  }
  return "sqrt(" + squared(along(a, f.origin, true)) + " + " + squared(along(b, f.origin, true)) +
         ")";
}
```
<!-- context:end -->

## Connections
- [[dot-leaf()_1]] - `calls` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[along()]] - `calls` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[either_way()]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[squared()]] - `calls` [EXTRACTED]
- [[string_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131