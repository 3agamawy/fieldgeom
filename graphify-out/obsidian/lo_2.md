---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 161"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_161
---

# lo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.h]] · [include/fieldgeom/brep/patch.h:80](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:80)

```cpp
  // The distance to the places of the face that are not on its boundary edges, as far as it is
  // below the limit asked with. `lo` is infinite when there is none. `hi` is infinite when no
  // such place is certain to be inside the face.
  double lo = std::numeric_limits<double>::infinity();
```
<!-- context:end -->

## Connections
- [[PatchFoot]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_161