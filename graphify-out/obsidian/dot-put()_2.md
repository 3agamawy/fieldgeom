---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 106"
location: "L552"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_106
---

# .put()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Sink::put` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:552](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:552)

```cpp
  FG_HD void put(double v) {
    if (to != nullptr) {
      to[size] = static_cast<float>(v);
    }
    ++size;
  }
```
<!-- context:end -->

## Connections
- [[dot-put()_2]] - `calls` [EXTRACTED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[Sink]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_106