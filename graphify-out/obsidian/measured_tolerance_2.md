---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 55"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_55
---

# measured_tolerance

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:49](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:49)

```cpp
  // The largest gap found, in millimetres: between a vertex and the end of an edge's curve, and
  // between an edge's curve and the surfaces of the faces that use it. The second is sampled at
  // 17 points along each edge, so it is a lower bound of the true gap.
  double measured_tolerance = 0.0;
```
<!-- context:end -->

## Connections
- [[SolidCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_55