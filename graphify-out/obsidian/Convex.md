---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 394"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_394
---

# Convex

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.h]] · [include/fieldgeom/mesh/export.h:90](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:90)

```cpp
  Smooth,   // the two faces have the same normal there: no crease, only a change of record
  Convex,   // an outside edge: the material is the narrow side
```
<!-- context:end -->

## Connections
- [[CreaseKind]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_394