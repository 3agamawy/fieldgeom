---
source_file: "include/fieldgeom/brep/bezier.h"
type: "code"
community: "Community 318"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_318
---

# PieceTangent

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PieceTangent` · in [[bezier.h]] · [include/fieldgeom/brep/bezier.h:69](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bezier.h:69)

```cpp
// What a caller may ask for besides the nearest point.
struct PieceTangent {
  IVec3 way;  // the way the curve runs at the nearest point. Not a unit vector
  // The nearest point lies strictly inside one piece, and no other place of the stretch may be
  // as near. Only then is `way` set.
  bool only = false;
};
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[NearEdges]] - `references` [EXTRACTED]
- [[bezier.h]] - `contains` [EXTRACTED]
- [[nearest_on()_2]] - `references` [EXTRACTED]
- [[only]] - `defines` [EXTRACTED]
- [[way_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_318