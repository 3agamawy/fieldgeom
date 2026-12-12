---
source_file: "include/fieldgeom/scan/compare.h"
type: "code"
community: "Community 359"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_359
---

# FaceCover

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::scan::FaceCover` · in [[compare.h]] · [include/fieldgeom/scan/compare.h:52](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/scan/compare.h:52)

```cpp
struct FaceCover {
  PatchId face;
  std::uint64_t points = 0;   // points of the part on this face
  std::uint64_t covered = 0;  // of those, the ones the scan reaches
  double share() const {
    return points == 0 ? 0.0 : static_cast<double>(covered) / static_cast<double>(points);
  }
  bool flagged() const { return points > 0 && covered == 0; }  // the scan shows none of it
};
```
<!-- context:end -->

## Connections
- [[dot-flagged()]] - `method` [EXTRACTED]
- [[dot-share()_3]] - `method` [EXTRACTED]
- [[Coverage]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[compare.h]] - `contains` [EXTRACTED]
- [[covered_4]] - `defines` [EXTRACTED]
- [[face_28]] - `defines` [EXTRACTED]
- [[points_23]] - `defines` [EXTRACTED]
- [[uint64_t_43]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_359