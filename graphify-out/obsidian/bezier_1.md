---
source_file: "src/boundary/curves.h"
type: "code"
community: "Community 278"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# bezier

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.h]] · [src/boundary/curves.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.h:57)

```cpp
  // Fitted: cubic Bezier pieces, four points each and the last shared with the next. Piece i runs
  // over the parameters i to i + 1.
  std::vector<Vec3> bezier;
```
<!-- context:end -->

## Connections
- [[Curve]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278