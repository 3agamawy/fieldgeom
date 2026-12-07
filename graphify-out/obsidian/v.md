---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 103"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_103
---

# v

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[elements.h]] · [src/mesh/elements.h:33](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h:33)

```cpp
  bool flipped = false;     // the material is on the other side: the leaf is cut away
  std::uint32_t place = 0;  // the leaf's placement, an index into Elements::places
  double v[6] = {};
```
<!-- context:end -->

## Connections
- [[Element]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_103