---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 116"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# .build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::build` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:111](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:111)

```cpp
  // Prepares a face. `sense` is +1 when the face's normal is its surface's, and -1 otherwise.
  // `runs` holds the boundary without the edges that the face uses twice. Returns nullptr, or
  // the reason as words that finish the sentence "its boundary ...".
  const char* build(PatchSurface surface, double sense, std::span<const BoundaryRun> runs,
                    double tolerance);
```
<!-- context:end -->

## Connections
- [[PatchFace]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116