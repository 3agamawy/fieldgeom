---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L300"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# .uneven_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::uneven_at` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:300](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:300)

```cpp
  // Near a pole the second derivatives change a lot over any piece, however small. Few points have
  // their nearest place there either.
  double uneven_at(const Vec3& centre) const {
    double most = uneven_;
    for (const Vec3& pole : poles_) {
      const double near = norm(centre - pole) / size_of_face_;
      most = near < 1e-3 ? kInf : std::max(most, std::min(kMostUneven, 0.1 * kUneven / near));
    }
    return most;
  }
```
<!-- context:end -->

## Connections
- [[dot-cut()_2]] - `calls` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_26