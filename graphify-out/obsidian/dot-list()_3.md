---
source_file: "apps/fg/view.h"
type: "code"
community: "Community 144"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_144
---

# .list()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::cli::PatchTable::list` · in [[view.h]] · [apps/fg/view.h:61](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.h:61)

```cpp
  const std::vector<eval::PatchId>& list() const { return list_; }  // number 1 comes first
```
<!-- context:end -->

## Connections
- [[PatchId]] - `references` [EXTRACTED]
- [[PatchTable]] - `method` [EXTRACTED]
- [[vector_26]] - `references` [EXTRACTED]
- [[view_slices_json()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_144