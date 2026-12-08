---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 137"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_137
---

# motions_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulator.h]] · [src/api/simulator.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h:64)

```cpp
  std::vector<std::unique_ptr<gpu::BrickEngine>> cards_;  // each with everything that stands
  std::shared_ptr<const Motions> motions_;                // looked over, and kept on every card
```
<!-- context:end -->

## Connections
- [[Simulator]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_137