---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 256"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_256
---

# Detail

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Detail` · in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:88](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:88)

```cpp
// Everything the reference backend knows about one point.
struct Detail {
  Sample sample;
  Interval field;  // contains the value of the min/max expression at the point
  Interval
      distance;  // contains the true signed distance; an end is infinite where nothing is known
  // When true, `closest` is a box that contains a point of the surface of the whole shape, and
  // no surface point is nearer than distance's bounds allow: the witness check passed.
  bool has_closest = false;
  IVec3 closest;
};
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Sample_1]] - `references` [EXTRACTED]
- [[closest_3]] - `defines` [EXTRACTED]
- [[distance_4]] - `defines` [EXTRACTED]
- [[evaluate()_1]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `references` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[field_1]] - `defines` [EXTRACTED]
- [[has_closest_1]] - `defines` [EXTRACTED]
- [[sample_10]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_256