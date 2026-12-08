---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 20"
location: "L130"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_20
---

# .crossings()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::crossings` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:130](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:130)

```cpp
  // Every place where the ray p + t way, t > 0, passes through the surface next to the face. False:
  // not certain, because the ray touches the surface, starts on it, or comes within `margin` of a
  // side of one of the leaves. `way` has length 1.
  bool crossings(const Vec3& p, const Vec3& way, double margin,
                 std::vector<PatchCrossing>& out) const;
```
<!-- context:end -->

## Connections
- [[dot-split()_1]] - `calls` [INFERRED]
- [[dot-stretches()]] - `calls` [INFERRED]
- [[PatchFace]] - `method` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_20