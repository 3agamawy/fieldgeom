---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 116"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# uneven()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:47)

```cpp
// How uneven a patch is: the turn and stretch of its tangents over it, along u and along v, as a
// share of their length. Returns the larger one, and which it is.
double uneven(const Control* c, int du, int dv, int& by) {
  const SurfacePoint q = patch::divided(patch::evaluate(c, du, dv, 0.5, 0.5));
  const double lu = norm(q.u);
  const double lv = norm(q.v);
  double uu = 0.0;
  double uv = 0.0;
  double vv = 0.0;
  for (int i = 0; i <= 2; ++i) {
    for (int j = 0; j <= 2; ++j) {
      const SurfacePoint k = patch::divided(patch::evaluate(c, du, dv, 0.5 * i, 0.5 * j));
      uu = std::max(uu, norm(k.uu));
      uv = std::max(uv, norm(k.uv));
      vv = std::max(vv, norm(k.vv));
    }
  }
  const double tiny = 1e-9 * (lu + lv) + 1e-300;
  const double along_u = uu / (lu + tiny) + uv / (lv + tiny);
  const double along_v = vv / (lv + tiny) + uv / (lu + tiny);
  by = along_u >= along_v ? 0 : 1;
  return std::max(along_u, along_v);
}
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[PatchFacecut_into_leaves()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[patch_trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116