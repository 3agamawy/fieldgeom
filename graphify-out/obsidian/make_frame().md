---
source_file: "src/core/vec.cpp"
type: "code"
community: "Community 28"
location: "L26"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_28
---

# make_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.cpp]] · [src/core/vec.cpp:26](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/vec.cpp:26)

```cpp
bool make_frame(Vec3 origin, Vec3 axis, Vec3 ref, Frame3& out, double& skew) {
  if (!is_finite(origin) || !is_finite(axis) || !is_finite(ref)) return false;
  const double na = norm(axis);
  const double nr = norm(ref);
  if (!(na > 0.0) || !(nr > 0.0) || !std::isfinite(na) || !std::isfinite(nr)) return false;
  const Vec3 z = axis / na;
  const Vec3 r = ref / nr;
  const double c = dot(z, r);
  const Vec3 xr = r - c * z;
  const double nx = norm(xr);
  // Parallel within rounding: there is no x direction to keep.
  if (!(nx > 1e-12)) return false;
  const Vec3 x = xr / nx;
  out = {origin, x, cross(z, x), z};
  skew = std::fabs(c);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-frame()_3]] - `calls` [INFERRED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Readerframe()]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[any_place()]] - `calls` [INFERRED]
- [[any_place()_1]] - `calls` [INFERRED]
- [[any_place()_3]] - `calls` [INFERRED]
- [[any_place()_2]] - `calls` [INFERRED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[is_finite()]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[vec.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_28