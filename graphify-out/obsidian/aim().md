---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# aim()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:30)

```cpp
// The unit vector along the middle of the box: a thin box around one true direction. A nearest
// point is built from it. Any direction gives a true point of the curve or surface, and the
// distance to that point is then measured, so nothing rests on the box being small: close to an
// axis or a centre, where the direction is poorly known, the result only gets a little wider.
// At the zero vector there is no direction, and the frame's x stands in.
IVec3 aim(const Interval& x, const Interval& y, const Interval& z) {
  IVec3 u;
  if (direction(IVec3(Interval(x.mid()), Interval(y.mid()), Interval(z.mid())), u)) {
    return u;
  }
  return IVec3(Vec3{1.0, 0.0, 0.0});
}
```
<!-- context:end -->

## Connections
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[aim_radial()]] - `calls` [EXTRACTED]
- [[direction()]] - `calls` [INFERRED]
- [[foot()]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity