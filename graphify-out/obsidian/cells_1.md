---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 135"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_135
---

# cells

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks.h]] · [include/fieldgeom/brep/bricks.h:32](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bricks.h:32)

```cpp
  double worth = 3e-5;         // if its share of the cube times its work is more than this
  int deepest = 12;            // how often the cube may be halved, at most brick::kLevels
  std::uint32_t cells = 16'000'000;  // a last limit: past it nothing is split
```
<!-- context:end -->

## Connections
- [[BrickOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_135