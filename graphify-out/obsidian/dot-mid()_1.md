---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 22"
location: "L46"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_22
---

# .mid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Interval::mid` · in [[interval.h]] · [include/fieldgeom/core/interval.h:46](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:46)

```cpp
  // A point of the interval near its middle. Finite for a bounded interval.
  double mid() const { return std::clamp(0.5 * lo_ + 0.5 * hi_, lo_, hi_); }
```
<!-- context:end -->

## Connections
- [[dot-Own()_1]] - `calls` [INFERRED]
- [[dot-add()_12]] - `calls` [INFERRED]
- [[dot-add_leaf()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-rad()]] - `calls` [EXTRACTED]
- [[dot-sampled()]] - `calls` [INFERRED]
- [[dot-take_apart()]] - `calls` [INFERRED]
- [[ElementsElements()]] - `calls` [INFERRED]
- [[Interval]] - `method` [EXTRACTED]
- [[agrees_with_its_formula()]] - `calls` [INFERRED]
- [[aim()]] - `calls` [INFERRED]
- [[ask()_5]] - `calls` [INFERRED]
- [[capsule_foot()]] - `calls` [INFERRED]
- [[check()_1]] - `calls` [INFERRED]
- [[cone_foot()]] - `calls` [INFERRED]
- [[curvature()_2]] - `calls` [INFERRED]
- [[cusp()]] - `calls` [INFERRED]
- [[cylinder_foot()]] - `calls` [INFERRED]
- [[eval()]] - `calls` [INFERRED]
- [[evaluate_with()]] - `calls` [INFERRED]
- [[expect_bricks()]] - `calls` [INFERRED]
- [[expect_foot()]] - `calls` [INFERRED]
- [[frame_of()_2]] - `calls` [INFERRED]
- [[level()]] - `calls` [INFERRED]
- [[nearest_on_ellipse()]] - `calls` [INFERRED]
- [[roots()]] - `calls` [INFERRED]
- [[shape_of()]] - `calls` [INFERRED]
- [[stage_slope()]] - `calls` [INFERRED]
- [[torus_foot()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_22