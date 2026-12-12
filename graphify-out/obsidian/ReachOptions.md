---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 399"
location: "L143"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_399
---

# ReachOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::dfm::ReachOptions` · in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:143](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:143)

```cpp
// ------------------------------------------------------------------------------------- reach
struct ReachOptions {
  // The tool comes along -way and leaves along +way. A point is reached when a straight line
  // from just above it leaves the part and the fixture along `way`, or along one of `rays`
  // directions on a cone of `cone` degrees around it when rays > 1.
  double cone = 0.0;
  std::uint32_t rays = 1;
  double lift = 0.0;  // how far above the point a line starts, mm. 0: 1/500 of the part's size
  // The lift is the fineness of the answer. A line counts as stopped when it comes within a
  // quarter of the lift of the part or the fixture. Where another face is nearer to the start
  // than the lift (the floor at the foot of a wall), the start moves away from it too, and the
  // straight way from the start back to the point must be free. What lies on the surface and is
  // thinner than half the lift is not seen.
};
```
<!-- context:end -->

## Connections
- [[11. Relations between bodies, and DFM queries_2]] - `references` [INFERRED]
- [[DfmRequest]] - `references` [EXTRACTED]
- [[cone_4]] - `defines` [EXTRACTED]
- [[dfm.h]] - `contains` [EXTRACTED]
- [[lift]] - `defines` [EXTRACTED]
- [[rays_1]] - `defines` [EXTRACTED]
- [[reach()]] - `references` [EXTRACTED]
- [[uint32_t_82]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_399