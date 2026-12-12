---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 241"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_241
---

# LeftBy

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuUse::LeftBy` · in [[engine.h]] · [include/fieldgeom/api/engine.h:78](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:78)

```cpp
  // Why, for each of `left` one reason.
  struct LeftBy {
    std::uint64_t exact = 0;    // exact answers were asked for, which only the processor gives
    std::uint64_t failed = 0;   // the card failed, or their part of space could not go there
    std::uint64_t outside = 0;  // outside the space the bricks cover
    // Their brick has no list of faces: too many faces are near, or float32 is too coarse there.
    std::uint64_t no_list = 0;
    std::uint64_t nothing = 0;  // nothing in their brick's list answers
    std::uint64_t dark = 0;     // a face that is not evaluated is about as near as the nearest one
    std::uint64_t unknown = 0;  // a face that is not evaluated may be the nearest
    // Something float32 cannot answer is near: a piece of a freeform face that is not proven, or
    // a face known only by its box.
    std::uint64_t box = 0;
    // Whether the foot lies inside its face cannot be told, and the face is near: an edge or a
    // seam is near.
    std::uint64_t trim = 0;
    std::uint64_t side = 0;  // the nearest things do not agree on the side
    // Several placed solids are near, and together they do not settle it.
    std::uint64_t together = 0;
    std::uint64_t wide = 0;  // answered, but with a bound wider than was allowed
    // Reason by reason.
    LeftBy& operator+=(const LeftBy& other);
    LeftBy& operator-=(const LeftBy& other);
  } left_by;
```
<!-- context:end -->

## Connections
- [[dot-operator+=()]] - `method` [EXTRACTED]
- [[GpuUse]] - `contains` [EXTRACTED]
- [[GpuUseLeftByoperator+=()]] - `references` [EXTRACTED]
- [[box_12]] - `defines` [EXTRACTED]
- [[count_left()]] - `references` [EXTRACTED]
- [[dark]] - `defines` [EXTRACTED]
- [[each()]] - `references` [EXTRACTED]
- [[exact_4]] - `defines` [EXTRACTED]
- [[failed]] - `defines` [EXTRACTED]
- [[no_list]] - `defines` [EXTRACTED]
- [[nothing_1]] - `defines` [EXTRACTED]
- [[outside_1]] - `defines` [EXTRACTED]
- [[side_13]] - `defines` [EXTRACTED]
- [[together]] - `defines` [EXTRACTED]
- [[trim_1]] - `defines` [EXTRACTED]
- [[uint64_t_31]] - `references` [EXTRACTED]
- [[unknown_5]] - `defines` [EXTRACTED]
- [[wide_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_241