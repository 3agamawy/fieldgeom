---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 296"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_296
---

# solid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.h]] · [include/fieldgeom/api/scene.h:144](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:144)

```cpp
  bool known = false;       // false: the patch does not belong to a solid of this scene
  std::uint32_t part = 0;   // index into ImportResult::parts
  std::uint32_t solid = 0;  // index into the part's Model::solids
```
<!-- context:end -->

## Connections
- [[PatchInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_296