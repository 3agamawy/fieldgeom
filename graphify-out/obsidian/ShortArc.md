---
source_file: "include/fieldgeom/brep/bezier.h"
type: "code"
community: "Community 408"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_408
---

# ShortArc

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::ShortArc` · in [[bezier.h]] · [include/fieldgeom/brep/bezier.h:90](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bezier.h:90)

```cpp
// A short part of a curve, and the straight segment or the circular arc that can stand in for it.
struct ShortArc {
  Vec3 from;  // the ends of the part, and of what stands in for it
  Vec3 to;
  // Proven: every point of the part has a point of the segment or arc within this distance, and
  // the other way round. Infinite when nothing is proven.
  double off = 0.0;
  double turn = 0.0;  // the part never runs at more than this angle to the way from `from` to `to`
  double radius = 0.0;  // 0: a segment
  Vec3 centre;
  Vec3 axis;  // the arc runs counterclockwise about it, through at most a sixth of a turn
  Box3 box;   // contains the part
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Link_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[axis_4]] - `defines` [EXTRACTED]
- [[bezier.h]] - `contains` [EXTRACTED]
- [[box_16]] - `defines` [EXTRACTED]
- [[centre_7]] - `defines` [EXTRACTED]
- [[from_9]] - `defines` [EXTRACTED]
- [[off_7]] - `defines` [EXTRACTED]
- [[on_stand_in()]] - `references` [EXTRACTED]
- [[radius_11]] - `defines` [EXTRACTED]
- [[short_arc()]] - `references` [EXTRACTED]
- [[to_8]] - `defines` [EXTRACTED]
- [[to_stand_in()]] - `references` [EXTRACTED]
- [[turn_6]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_408