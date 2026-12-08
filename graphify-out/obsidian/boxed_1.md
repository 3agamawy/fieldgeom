---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 187"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_187
---

# boxed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:87](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:87)

```cpp
  // For a surface that is not evaluated: a box that holds the whole surface, when the importer
  // could establish one. A B-spline surface lies inside the box of its control points as long
  // as every weight is positive. Without a box nothing says how far the surface reaches.
  bool boxed = false;
```
<!-- context:end -->

## Connections
- [[Surface]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_187