---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 94"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_94
---

# Hyperbola

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:59)

```cpp
  BSpline = 3,      // evaluated as pieces (brep/bezier.h) when its numbers could be read
  Unsupported = 4,  // anything else, or one of the others with invalid values
  Hyperbola = 5,    // these two are evaluated as one piece each
```
<!-- context:end -->

## Connections
- [[CurveKind]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_94