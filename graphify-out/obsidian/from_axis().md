---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 187"
location: "L267"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_187
---

# from_axis()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:267](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:267)

```cpp
// How far from the axis of a round leaf.
std::string from_axis(const Frame3& f) {
  Vec3 a = f.x;
  Vec3 b = f.y;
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
- [[cross()_4]] - `calls` [INFERRED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[norm()_1]] - `calls` [INFERRED]
- [[squared()]] - `calls` [EXTRACTED]
- [[string_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_187