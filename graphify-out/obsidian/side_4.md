---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 103"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_103
---

# side

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[elements.h]] · [src/mesh/elements.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h:30)

```cpp
  // BoxPart: -1, 0 or +1 per axis, the axes the part faces. Arc: which side of its centre it
  // keeps to, away from the axis and along it (0: both).
  signed char side[3] = {0, 0, 0};
```
<!-- context:end -->

## Connections
- [[Element]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_103