---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 106"
location: "L123"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_106
---

# PartsT

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::PartsT` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:123](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:123)

```cpp
template <class R>
struct PartsT {
  const FaceT<R>* faces;
  const CurveT<R>* curves;
  const UseT<R>* uses;
  const std::uint32_t* ends;  // curve << 1 | which end
};
```
<!-- context:end -->

## Connections
- [[Batch]] - `references` [EXTRACTED]
- [[CurveT]] - `references` [EXTRACTED]
- [[FaceT]] - `references` [EXTRACTED]
- [[Fine]] - `references` [EXTRACTED]
- [[UseT]] - `references` [EXTRACTED]
- [[beaten()]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[build_tree()]] - `references` [EXTRACTED]
- [[curves]] - `defines` [EXTRACTED]
- [[ends_2]] - `defines` [EXTRACTED]
- [[faces]] - `defines` [EXTRACTED]
- [[fine_of()]] - `references` [EXTRACTED]
- [[grow()_2]] - `references` [EXTRACTED]
- [[uint32_t_50]] - `references` [EXTRACTED]
- [[uses]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_106