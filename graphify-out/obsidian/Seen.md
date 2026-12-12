---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 373"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_373
---

# Seen

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::Seen` · in [[elements.h]] · [src/mesh/elements.h:37](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h:37)

```cpp
// Where an element is, seen from a point.
struct Seen {
  double distance = 0.0;  // to the element, or less
  Vec3 point;             // the nearest point of the element
  Vec3 toward;            // unit vector from the seeing point to it
  Vec3 normal;            // unit vector out of the material there
  double radius = 0.0;    // the smallest radius of curvature there. Infinite for a flat piece
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[distance_6]] - `defines` [EXTRACTED]
- [[elements.h]] - `contains` [EXTRACTED]
- [[normal_10]] - `defines` [EXTRACTED]
- [[point_14]] - `defines` [EXTRACTED]
- [[radius_9]] - `defines` [EXTRACTED]
- [[toward]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_373