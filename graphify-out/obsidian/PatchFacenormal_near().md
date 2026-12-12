---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 116"
location: "L900"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# PatchFace::normal_near()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::normal_near` · in [[patch.cpp]] · [src/brep/patch.cpp:900](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:900)

```cpp
bool PatchFace::normal_near(const Vec3& x, double off, IVec3& normal) const {
  const PatchFoot foot = nearest_untrimmed(x);
  if (!(foot.hi < kInf) || !(norm(foot.normal) > 0.0)) {
    return false;
  }
  const SurfacePoint q = point_at(surface_, foot.u, foot.v);
  const double e = dot(q.u, q.u);
  const double g = dot(q.v, q.v);
  const double f = dot(q.u, q.v);
  const double rest = 1.0 - f * f / (e * g);
  if (!(e > 0.0) || !(g > 0.0) || !(rest > 1e-6)) {
    return false;
  }
  // How fast the normal turns: at most this much for each millimetre.
  const double bend =
      (std::fabs(dot(q.uu, foot.normal)) / e + std::fabs(dot(q.vv, foot.normal)) / g +
       2.0 * std::fabs(dot(q.uv, foot.normal)) / std::sqrt(e * g)) /
      rest;
  const double turn = 2.0 * bend * (off + foot.hi) + 1e-9;
  if (!(turn < 0.3)) {
    return false;
  }
  normal = inflate(IVec3(foot.normal), turn);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-nearest_untrimmed()]] - `calls` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[PatchFace]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[inflate()]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[point_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116