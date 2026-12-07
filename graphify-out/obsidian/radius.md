---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 195"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_195
---

# radius

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[elements.h]] · [src/mesh/elements.h:42](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h:42)

```cpp
  Vec3 toward;            // unit vector from the seeing point to it
  Vec3 normal;            // unit vector out of the material there
  double radius = 0.0;    // the smallest radius of curvature there. Infinite for a flat piece
```
<!-- context:end -->

## Connections
- [[Seen]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_195