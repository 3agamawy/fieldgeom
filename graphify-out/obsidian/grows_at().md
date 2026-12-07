---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 104"
location: "L259"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# grows_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:259](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:259)

```cpp
// The way an edge runs at a point of it, the way its parameter grows. Line and circle only.
Vec3 grows_at(const Stretch& st, const Vec3& x) {
  return st.kind == CurveKind::Line ? st.frame.x : unit(cross(st.frame.z, x - st.frame.origin));
}
```
<!-- context:end -->

## Connections
- [[dot-boundary()]] - `calls` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[corners_of()]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[unit()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104