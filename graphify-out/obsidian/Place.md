---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 103"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_103
---

# Place

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::Elements::Place` · in [[elements.h]] · [src/mesh/elements.h:60](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h:60)

```cpp
  // A leaf in the world, in plain numbers: own = m * p + c, and an own length times `stretch` is
  // a world length.
  struct Place {
    double m[3][3] = {};
    Vec3 c;
    double stretch = 1.0;
    double level = 0.0;  // the surface is where the leaf's distance is this, in the leaf's lengths
    std::uint32_t leaf = 0;
    bool rounded = false;
  };
```
<!-- context:end -->

## Connections
- [[Elements]] - `contains` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[c]] - `defines` [EXTRACTED]
- [[leaf_1]] - `defines` [EXTRACTED]
- [[level_1]] - `defines` [EXTRACTED]
- [[m]] - `defines` [EXTRACTED]
- [[rounded]] - `defines` [EXTRACTED]
- [[stretch_1]] - `defines` [EXTRACTED]
- [[uint32_t_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_103