---
source_file: "include/fieldgeom/mesh/surface.h"
type: "code"
community: "Community 121"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_121
---

# triangles

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.h]] · [include/fieldgeom/mesh/surface.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/surface.h:41)

```cpp
  std::vector<std::uint32_t> patch;      // an index into `patches`
  std::vector<eval::PatchId> patches;    // the surfaces that are drawn, each once
  std::vector<std::uint32_t> triangles;  // three corners each, counter-clockwise from outside
```
<!-- context:end -->

## Connections
- [[Surface_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_121