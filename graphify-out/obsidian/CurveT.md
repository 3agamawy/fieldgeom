---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 66"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_66
---

# CurveT

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::CurveT` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:85](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:85)

```cpp
// A line, an arc, a point or a box. `kind` and `flags` are those of brick_kernel.h.
template <class R>
struct CurveT {
  P<R> o;       // Line: its start. Circle: the centre. Point: the point
  P<R> z;       // Line: its way. Circle: the axis
  P<R> n0, v0;  // an arc's start: the plane through it and the axis, and the point
  P<R> n1, v1;  // and its end
  P<R> lo, hi;  // a box around it
  R radius;
  R len;  // of a line
  R fat;  // a link: it and its edge are within this of the segment between its ends
  R off;  // a link: how far its edge may be off
  R err;  // what the arithmetic may add to a distance
  std::uint32_t kind;
  std::uint32_t flags;
};
```
<!-- context:end -->

## Connections
- [[dot-add()_5]] - `references` [EXTRACTED]
- [[dot-beats()]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[PartsT]] - `references` [EXTRACTED]
- [[Tables]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[err_3]] - `defines` [EXTRACTED]
- [[fat_1]] - `defines` [EXTRACTED]
- [[flags]] - `defines` [EXTRACTED]
- [[hi_5]] - `defines` [EXTRACTED]
- [[kind_20]] - `defines` [EXTRACTED]
- [[len]] - `defines` [EXTRACTED]
- [[lo_5]] - `defines` [EXTRACTED]
- [[n0]] - `defines` [EXTRACTED]
- [[n1]] - `defines` [EXTRACTED]
- [[near_to()]] - `references` [EXTRACTED]
- [[o_3]] - `defines` [EXTRACTED]
- [[off_2]] - `defines` [EXTRACTED]
- [[radius_2]] - `defines` [EXTRACTED]
- [[span()]] - `references` [EXTRACTED]
- [[uint32_t_2]] - `references` [EXTRACTED]
- [[v0_2]] - `defines` [EXTRACTED]
- [[v1_2]] - `defines` [EXTRACTED]
- [[z_11]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_66