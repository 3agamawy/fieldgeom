---
source_file: "include/fieldgeom/feature/recognise.h"
type: "code"
community: "Community 416"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_416
---

# Widens

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.h]] · [include/fieldgeom/feature/recognise.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/recognise.h:62)

```cpp
            // stands on it
  Flat,     // a flat face square to the axis fills the rim: the floor of a hole, the top of a boss
  Step,     // a flat face inside the rim that does not fill it: a step, or a smaller hole in it
  Widens,   // a cone on the same axis that widens away from the wall
```
<!-- context:end -->

## Connections
- [[RoundEnd]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_416