---
source_file: "include/fieldgeom/api/simulate.h"
type: "code"
community: "Community 194"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_194
---

# Motions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Motions` · in [[apisimulate.h]] · [include/fieldgeom/api/simulate.h:22](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/simulate.h:22)

```cpp
// What moves, and where to. Not changed once it was used: the engine knows it again by its address.
struct Motions {
  std::vector<brep::brick::Ball> body;   // the tool with its holder
  std::vector<brep::brick::Pose> poses;  // Pose::run is the motion, Pose::design is 0
  std::uint32_t runs = 0;                // how many motions
};
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[Simulation]] - `references` [EXTRACTED]
- [[apisimulate.h]] - `contains` [EXTRACTED]
- [[body_2]] - `defines` [EXTRACTED]
- [[poses_1]] - `defines` [EXTRACTED]
- [[runs_2]] - `defines` [EXTRACTED]
- [[uint32_t_40]] - `references` [EXTRACTED]
- [[vector_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_194