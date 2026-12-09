---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 196"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# boxed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:94](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:94)

```cpp
  // For a B-spline surface: a box that holds the whole surface, when the importer could establish
  // one. It lies inside the box of its control points as long as every weight is positive. It is
  // what is left of a face that cannot be evaluated: without a box nothing says how far it reaches.
  bool boxed = false;
```
<!-- context:end -->

## Connections
- [[Surface]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196