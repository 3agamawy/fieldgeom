---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 106"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_106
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
- [[dot-add()_8]] - `references` [EXTRACTED]
- [[dot-beats()]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[PartsT]] - `references` [EXTRACTED]
- [[Tables]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[err]] - `defines` [EXTRACTED]
- [[fat]] - `defines` [EXTRACTED]
- [[flags]] - `defines` [EXTRACTED]
- [[hi]] - `defines` [EXTRACTED]
- [[kind_8]] - `defines` [EXTRACTED]
- [[len]] - `defines` [EXTRACTED]
- [[lo]] - `defines` [EXTRACTED]
- [[n0]] - `defines` [EXTRACTED]
- [[n1]] - `defines` [EXTRACTED]
- [[near_to()]] - `references` [EXTRACTED]
- [[o]] - `defines` [EXTRACTED]
- [[off_1]] - `defines` [EXTRACTED]
- [[radius]] - `defines` [EXTRACTED]
- [[span()]] - `references` [EXTRACTED]
- [[uint32_t_4]] - `references` [EXTRACTED]
- [[v0]] - `defines` [EXTRACTED]
- [[v1]] - `defines` [EXTRACTED]
- [[z]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_106