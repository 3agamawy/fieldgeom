---
source_file: "src/brep/patch_ray.cpp"
type: "code"
community: "Community 158"
location: "L276"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_158
---

# PatchFace::crossings()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::crossings` · in [[patch_ray.cpp]] · [src/brep/patch_ray.cpp:276](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_ray.cpp:276)

```cpp
bool PatchFace::crossings(const Vec3& p, const Vec3& way, double margin,
                          std::vector<PatchCrossing>& out) const {
  return PatchRay(*this, p, way, margin).run(out);
}
```
<!-- context:end -->

## Connections
- [[dot-PatchRay()]] - `calls` [EXTRACTED]
- [[PatchCrossing]] - `references` [EXTRACTED]
- [[PatchFace]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[patch_ray.cpp]] - `contains` [EXTRACTED]
- [[vector_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_158