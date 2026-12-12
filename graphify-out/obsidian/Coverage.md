---
source_file: "include/fieldgeom/scan/compare.h"
type: "code"
community: "Community 359"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_359
---

# Coverage

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::scan::Coverage` · in [[compare.h]] · [include/fieldgeom/scan/compare.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/scan/compare.h:62)

```cpp
struct Coverage {
  double reach = 0.0;            // mm: a point is covered when a triangle is no farther than this
  std::vector<FaceCover> faces;  // sorted by the record's bits
  std::uint64_t points = 0;
  std::uint64_t covered = 0;
  std::uint64_t flagged = 0;  // faces at 0%
  std::string note;           // no answer: why
};
```
<!-- context:end -->

## Connections
- [[FaceCover]] - `references` [EXTRACTED]
- [[compare.h]] - `contains` [EXTRACTED]
- [[covered_3]] - `defines` [EXTRACTED]
- [[faces_16]] - `defines` [EXTRACTED]
- [[flagged]] - `defines` [EXTRACTED]
- [[note_6]] - `defines` [EXTRACTED]
- [[points_22]] - `defines` [EXTRACTED]
- [[reach_8]] - `defines` [EXTRACTED]
- [[string_100]] - `references` [EXTRACTED]
- [[uint64_t_43]] - `references` [EXTRACTED]
- [[vector_106]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_359