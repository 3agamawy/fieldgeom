---
source_file: "include/fieldgeom/brep/brick_fine.h"
type: "code"
community: "Community 182"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_182
---

# Fine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Fine` · in [[brick_fine.h]] · [include/fieldgeom/brep/brick_fine.h:22](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_fine.h:22)

```cpp
struct Fine {
  PartsT<double> parts;
  const std::uint32_t* face_at;  // by a face's name: which of parts.faces it is, or kNoFace
  std::uint32_t names;
  P<double> mid;  // everything in `parts` is relative to this
  double error;   // how far a piece may be off: rounding and the gaps of the file
};
```
<!-- context:end -->

## Connections
- [[FineVote]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[PartsT]] - `references` [EXTRACTED]
- [[brick_fine.h]] - `contains` [EXTRACTED]
- [[error_1]] - `defines` [EXTRACTED]
- [[face_at]] - `defines` [EXTRACTED]
- [[mid]] - `defines` [EXTRACTED]
- [[names_1]] - `defines` [EXTRACTED]
- [[parts_3]] - `defines` [EXTRACTED]
- [[uint32_t_30]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_182