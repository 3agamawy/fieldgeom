---
source_file: "include/fieldgeom/feature/recognise.h"
type: "code"
community: "Community 275"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_275
---

# Seat

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.h]] · [include/fieldgeom/feature/recognise.h:46](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/recognise.h:46)

```cpp
  Hole,         // a cylinder with the material outside, all the way round
  Countersink,  // a cone that widens from a hole to the face the hole opens on
  Seat,         // a cone between a wider and a narrower hole on one axis
```
<!-- context:end -->

## Connections
- [[RoundKind]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_275