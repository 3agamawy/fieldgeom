---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# frame_along()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:33](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:33)

```cpp
// A frame whose z runs along `axis`, with its origin at `at`.
Frame3 frame_along(const Vec3& at, const Vec3& axis) {
  Frame3 f;
  f.origin = at;
  f.z = unit(axis);
  const Vec3 other = std::abs(f.z.x) < 0.6 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0};
  f.x = unit(cross(other, f.z));
  f.y = cross(f.z, f.x);
  return f;
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[placed()_1]] - `calls` [EXTRACTED]
- [[ring_places()]] - `calls` [EXTRACTED]
- [[unit()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172