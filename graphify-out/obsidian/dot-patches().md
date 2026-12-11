---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 184"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# .patches()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSurface::patches` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:57)

```cpp
  std::size_t patches() const { return (ku.size() - 1) * (kv.size() - 1); }
```
<!-- context:end -->

## Connections
- [[dot-size()_1]] - `calls` [EXTRACTED]
- [[PatchSurface]] - `method` [EXTRACTED]
- [[size_t_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184