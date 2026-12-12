---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Community 28"
location: "L35"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_28
---

# hypot2()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:35)

```cpp
// The length of (x, y). The engine calls this and never the standard library's function for it:
// that one is not rounded the same way by every C library, and the engine's answers are to be the
// same bits on every computer. A square root, a sum and a product are fixed by IEEE 754. Measured
// on 2026-12-11: the function of the Windows library gave these very bits in 1,800,000 of
// 1,800,000 pairs, and was not the correctly rounded value in 34,345 of 200,000, where a library
// that rounds correctly gives another last bit. The squares must not overflow: no length in the
// engine is near 1e154.
inline double hypot2(double x, double y) { return std::sqrt(x * x + y * y); }
```
<!-- context:end -->

## Connections
- [[3. Directed rounding behind one trait, and a Linux build built on 2026-12-10]] - `references` [INFERRED]
- [[dot-add_leaf()]] - `calls` [INFERRED]
- [[dot-around()]] - `calls` [INFERRED]
- [[dot-cut()_2]] - `calls` [INFERRED]
- [[dot-far_from()]] - `calls` [INFERRED]
- [[dot-join()_3]] - `calls` [INFERRED]
- [[dot-normal_of()]] - `calls` [INFERRED]
- [[dot-off_face()]] - `calls` [INFERRED]
- [[dot-scaled()]] - `calls` [INFERRED]
- [[dot-see()]] - `calls` [INFERRED]
- [[Look]] - `calls` [INFERRED]
- [[PatchFaceinside()]] - `calls` [INFERRED]
- [[Sweptsample()]] - `calls` [INFERRED]
- [[Trace]] - `calls` [INFERRED]
- [[apex_side()]] - `calls` [INFERRED]
- [[balls()]] - `calls` [INFERRED]
- [[bend()]] - `calls` [INFERRED]
- [[corners_of()]] - `calls` [INFERRED]
- [[fill()]] - `calls` [INFERRED]
- [[keep_one_stretch()]] - `calls` [INFERRED]
- [[make_stretch()]] - `calls` [INFERRED]
- [[meet()]] - `calls` [INFERRED]
- [[meet_flat()]] - `calls` [INFERRED]
- [[prepare_torus()]] - `calls` [INFERRED]
- [[short_arc()]] - `calls` [INFERRED]
- [[stage_slope()]] - `calls` [INFERRED]
- [[travel()]] - `calls` [INFERRED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_28