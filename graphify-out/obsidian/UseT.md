---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 9"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_9
---

# UseT

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::UseT` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:101](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:101)

```cpp
// A curve as a face's boundary or as an entry of a cell has it.
template <class R>
struct UseT {
  P<R> n;               // Line, Point: the stored normal. Circle: NR NZ
  std::uint32_t curve;  // in PartsT::curves
  std::uint32_t name;   // the face a cell's entry names
  std::uint32_t by;     // a point: the curves that end there, in PartsT::ends. Patch: its tree
  std::uint32_t by_count;
};
```
<!-- context:end -->

## Connections
- [[dot-on_patch()]] - `references` [EXTRACTED]
- [[dot-patch_near()]] - `references` [EXTRACTED]
- [[dot-pieces_of()]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[PartsT]] - `references` [EXTRACTED]
- [[Tables]] - `references` [EXTRACTED]
- [[beaten()]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[by_2]] - `defines` [EXTRACTED]
- [[by_count]] - `defines` [EXTRACTED]
- [[curve_19]] - `defines` [EXTRACTED]
- [[curve()]] - `references` [EXTRACTED]
- [[n_6]] - `defines` [EXTRACTED]
- [[name_37]] - `defines` [EXTRACTED]
- [[uint32_t_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_9