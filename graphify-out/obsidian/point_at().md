---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 116"
location: "L609"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# point_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:609](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:609)

```cpp
SurfacePoint point_at(const PatchSurface& s, double u, double v) {
  double a = 0.0;
  double b = 0.0;
  const std::size_t i = patch::cell(s.ku, u, a);
  const std::size_t j = patch::cell(s.kv, v, b);
  const std::size_t at = (i * (s.kv.size() - 1) + j) * static_cast<std::size_t>(s.size());
  const SurfacePoint q = patch::divided(patch::evaluate(&s.points[at], s.du, s.dv, a, b));
  const double pu = 1.0 / (s.ku[i + 1] - s.ku[i]);
  const double pv = 1.0 / (s.kv[j + 1] - s.kv[j]);
  return {q.at, pu * q.u, pv * q.v, (pu * pu) * q.uu, (pu * pv) * q.uv, (pv * pv) * q.vv};
}
```
<!-- context:end -->

## Connections
- [[dot-size()_2]] - `calls` [INFERRED]
- [[PatchFacemiddle()]] - `calls` [EXTRACTED]
- [[PatchFacenormal_near()]] - `calls` [EXTRACTED]
- [[PatchSurface]] - `references` [EXTRACTED]
- [[SurfacePoint]] - `references` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116