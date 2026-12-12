---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 155"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# Side

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::Side` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:146](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:146)

```cpp
  // A straight piece of the boundary in the plane of the parameters, the face on its left.
  struct Side {
    double a[2];
    double b[2];
    double band = 0.0;  // the true boundary is within this of it
    std::uint32_t before = kNoIndex;
    std::uint32_t after = kNoIndex;
  };
```
<!-- context:end -->

## Connections
- [[PatchFace]] - `contains` [EXTRACTED]
- [[a_2]] - `defines` [EXTRACTED]
- [[after]] - `defines` [EXTRACTED]
- [[b_1]] - `defines` [EXTRACTED]
- [[band_1]] - `defines` [EXTRACTED]
- [[before_1]] - `defines` [EXTRACTED]
- [[uint32_t_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155