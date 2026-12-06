---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Real Files Tests"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# has_face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.h]] · [include/fieldgeom/api/scene.h:88](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:88)

```cpp
  std::uint32_t solid = 0;  // index into the part's Model::solids
  std::uint32_t face = 0;   // index into the part's Model::faces
  bool has_face = false;    // false: the result names no face (far from every face, or unknown)
```
<!-- context:end -->

## Connections
- [[PatchInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests