---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 268"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_268
---

# cusp_side()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:87](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:87)

```cpp
// A corner x where both edges run off the same way, as where a rounding runs out. It is the nearest
// point of the boundary only for places behind it, and they are all on one side: outside where the
// face ends in a point there, inside where the point is cut into the face. Two places behind it
// are asked. Zero: they cannot tell, or disagree.
Vec3 cusp_side(const FaceSet::Data& d, const PFace& f, const Vec3& x, const Vec3& way) {
  Tri side[2];
  for (const int i : {0, 1}) {
    const double back = (i == 0 ? 1e-3 : 1e-2) + 10.0 * d.info.tolerance;
    side[i] = in_trim(d, f, foot(f.g, x - back * way).point);
  }
  if (side[0] != side[1] || side[0] == Tri::Maybe) {
    return {};
  }
  return side[0] == Tri::No ? way : -way;
}
```
<!-- context:end -->

## Connections
- [[dot-in_trim()]] - `calls` [INFERRED]
- [[Data_1]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[corners_of()]] - `calls` [EXTRACTED]
- [[foot_5]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_268