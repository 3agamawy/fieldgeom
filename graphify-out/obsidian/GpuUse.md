---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 316"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_316
---

# GpuUse

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuUse` · in [[engine.h]] · [include/fieldgeom/api/engine.h:70](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:70)

```cpp
// What the graphics card did for a job.
struct GpuUse {
  bool used = false;
  std::string why;           // not used, or it failed on the way: why
  std::string device;        // its name
  double preparing = 0.0;    // seconds to bring the solids there, when this job had to
  std::uint64_t points = 0;  // points it was asked about
  std::uint64_t left = 0;    // those the processor answered, because the card could not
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
  double asking = 0.0;  // seconds that took
  // The parts of space the bricks were cut into, because the card could not hold them all at
  // once: 1 when it could. They go to the card one after the other.
  std::uint32_t groups = 0;
  std::uint64_t memory = 0;  // bytes the bricks and their tables take there, all parts together
  // Not used because its bricks did not fit in the memory left for them: the bytes they would
  // need at least. 0 otherwise.
  std::uint64_t needed = 0;
};
```
<!-- context:end -->

## Connections
- [[3 (A). The page says what the GPU did]] - `references` [INFERRED]
- [[LeftBy]] - `contains` [EXTRACTED]
- [[asking]] - `defines` [EXTRACTED]
- [[device_1]] - `defines` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[groups]] - `defines` [EXTRACTED]
- [[left_3]] - `defines` [EXTRACTED]
- [[left_by]] - `defines` [EXTRACTED]
- [[memory_6]] - `defines` [EXTRACTED]
- [[needed_1]] - `defines` [EXTRACTED]
- [[points_19]] - `defines` [EXTRACTED]
- [[preparing_1]] - `defines` [EXTRACTED]
- [[string_120]] - `references` [EXTRACTED]
- [[uint32_t_68]] - `references` [EXTRACTED]
- [[uint64_t_61]] - `references` [EXTRACTED]
- [[used_2]] - `defines` [EXTRACTED]
- [[why_5]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_316