---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 103"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_103
---

# .same_skin()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::Elements::same_skin` · in [[elements.h]] · [src/mesh/elements.h:52](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h:52)

```cpp
  // Two pieces of one offset shape run into each other without an edge.
  bool same_skin(std::uint32_t a, std::uint32_t b) const {
    return list_[a].place == list_[b].place && places_[list_[a].place].rounded;
  }
```
<!-- context:end -->

## Connections
- [[Elements]] - `method` [EXTRACTED]
- [[uint32_t_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_103