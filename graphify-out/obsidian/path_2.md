---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Real Files Tests"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# path

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.h]] · [include/fieldgeom/api/scene.h:90](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:90)

```cpp
  std::uint32_t root = kNoComponent;  // the root component the patch is under, when there is one
  std::vector<std::uint32_t> path;    // indices into Scene::occurrences, from the root down
```
<!-- context:end -->

## Connections
- [[PatchInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests