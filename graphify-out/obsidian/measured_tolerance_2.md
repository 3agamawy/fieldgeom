---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 61"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_61
---

# measured_tolerance

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:71](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:71)

```cpp
  // The largest gap found, in millimetres: between a vertex and the end of an edge's curve, and
  // between an edge's curve and the surfaces of the faces that use it. The second is sampled at
  // 17 points along each edge, and on a B-spline curve at 16 more for each further stretch
  // between two knots, so it is a lower bound of the true gap.
  double measured_tolerance = 0.0;
```
<!-- context:end -->

## Connections
- [[SolidCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_61