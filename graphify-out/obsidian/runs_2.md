---
source_file: "include/fieldgeom/api/simulate.h"
type: "code"
community: "Community 296"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_296
---

# runs

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apisimulate.h]] · [include/fieldgeom/api/simulate.h:25](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/simulate.h:25)

```cpp
  std::vector<brep::brick::Ball> body;   // the tool with its holder
  std::vector<brep::brick::Pose> poses;  // Pose::run is the motion, Pose::design is 0
  std::uint32_t runs = 0;                // how many motions
```
<!-- context:end -->

## Connections
- [[Motions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_296