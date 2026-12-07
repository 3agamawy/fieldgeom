---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 104"
location: "L263"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# left_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:263](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:263)

```cpp
// The way into the face from a point of its boundary.
Vec3 left_of(const PFace& f, bool along, const Vec3& x, const Vec3& grows) {
  IVec3 n;
  if (!normal_at(f.g, IVec3(x), n)) {
    return {};
  }
  return unit(cross(f.sense * n.mid(), (along ? 1.0 : -1.0) * grows));
}
```
<!-- context:end -->

## Connections
- [[dot-boundary()]] - `calls` [EXTRACTED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[PFace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[corners_of()]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[normal_at()]] - `calls` [INFERRED]
- [[unit()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104