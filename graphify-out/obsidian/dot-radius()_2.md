---
source_file: "include/fieldgeom/query/curvature.h"
type: "code"
community: "Community 299"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_299
---

# .radius()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::query::Curvature::radius` · in [[querycurvature.h]] · [include/fieldgeom/query/curvature.h:66](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/curvature.h:66)

```cpp
  // The radius that goes with a curvature, mm. Infinite for a flat direction. Negative: hollow.
  static double radius(double k) { return 1.0 / k; }
```
<!-- context:end -->

## Connections
- [[Curvature]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_299