---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 116"
location: "L595"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# PatchFace::middle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::middle` · in [[patch.cpp]] · [src/brep/patch.cpp:595](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:595)

```cpp
bool PatchFace::middle(std::size_t leaf, Vec3& at, Vec3& normal) const {
  const double u = 0.5 * (leaves_[leaf].u0 + leaves_[leaf].u1);
  const double v = 0.5 * (leaves_[leaf].v0 + leaves_[leaf].v1);
  const SurfacePoint q = point_at(surface_, u, v);
  const Vec3 n = cross(q.u, q.v);
  const double length = norm(n);
  if (!(length > 0.0) || inside(u, v) != Tri::Yes) {
    return false;
  }
  at = q.at;
  normal = n / length;
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-inside()]] - `calls` [EXTRACTED]
- [[PatchFace]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[point_at()]] - `calls` [EXTRACTED]
- [[size_t_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116