---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 14"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_14
---

# stage

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.h]] · [include/fieldgeom/sweep/sweep.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h:75)

```cpp
  Vec3 gradient;            // unit vector, the direction in which the field grows
  std::uint32_t move = 0;   // the move the answer comes from
  std::uint32_t stage = 0;  // the stage of the tool the answer comes from
```
<!-- context:end -->

## Connections
- [[SweptSample]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_14