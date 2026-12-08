---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 262"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_262
---

# PatchFoot

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFoot` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:76](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:76)

```cpp
// What a freeform face says about a point.
struct PatchFoot {
  // The distance to the places of the face that are not on its boundary edges, as far as it is
  // below the limit asked with. `lo` is infinite when there is none. `hi` is infinite when no
  // such place is certain to be inside the face.
  double lo = std::numeric_limits<double>::infinity();
  double hi = std::numeric_limits<double>::infinity();
  Vec3 at;      // the nearest place found. It is inside the face when `hi` is finite
  Vec3 normal;  // the surface's normal there, of length 1, or zero where it has none
  double u = 0.0;
  double v = 0.0;
  // +1: the point is on the side the surface's normal points to. -1: on the other side.
  // 0: not certain.
  int side = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-answer()]] - `references` [EXTRACTED]
- [[dot-run()_12]] - `references` [EXTRACTED]
- [[PatchFacenearest()]] - `references` [EXTRACTED]
- [[PatchFacenearest_untrimmed()]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at_20]] - `defines` [EXTRACTED]
- [[hi_10]] - `defines` [EXTRACTED]
- [[lo_11]] - `defines` [EXTRACTED]
- [[normal_4]] - `defines` [EXTRACTED]
- [[patch.h]] - `contains` [EXTRACTED]
- [[side_9]] - `defines` [EXTRACTED]
- [[u_3]] - `defines` [EXTRACTED]
- [[v_7]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_262