---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 269"
location: "L563"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_269
---

# .set()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Sink::set` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:563](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:563)

```cpp
  FG_HD void set(std::uint32_t at, std::uint32_t w) {
    if (to != nullptr) {
      std::memcpy(to + at, &w, 4);
    }
  }
```
<!-- context:end -->

## Connections
- [[FG_HD]] - `references` [EXTRACTED]
- [[Sink]] - `method` [EXTRACTED]
- [[uint32_t_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_269