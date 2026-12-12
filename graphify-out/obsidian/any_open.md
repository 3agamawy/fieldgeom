---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 386"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_386
---

# any_open

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.h]] · [include/fieldgeom/view/direct.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:55)

```cpp
  std::vector<std::uint8_t> full;  // nx * ny * nz, x fastest
  std::uint64_t cells = 0;         // of them full
  bool any_open = false;           // a cell where the field has no bound is in it
```
<!-- context:end -->

## Connections
- [[Occupancy]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_386