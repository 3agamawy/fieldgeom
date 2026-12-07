---
source_file: "include/fieldgeom/mesh/surface.h"
type: "code"
community: "Community 121"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_121
---

# patches

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.h]] · [include/fieldgeom/mesh/surface.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/surface.h:40)

```cpp
  std::vector<Vec3> normals;             // unit vectors, out of the material
  std::vector<std::uint32_t> patch;      // an index into `patches`
  std::vector<eval::PatchId> patches;    // the surfaces that are drawn, each once
```
<!-- context:end -->

## Connections
- [[Surface_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_121