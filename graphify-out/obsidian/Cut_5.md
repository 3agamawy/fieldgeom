---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 441"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_441
---

# Cut

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.h]] · [include/fieldgeom/view/direct.h:74](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:74)

```cpp
  NotProven,  // zero cannot be excluded here, and no proof was found either way
  Open,       // the field has no bound here, or the ray ran out of steps: nothing is claimed
  Cut,        // the ray enters the kept side of the cut in the material, and that is proven
```
<!-- context:end -->

## Connections
- [[Hit_1]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_441