---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 104"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# cells

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks.h]] · [include/fieldgeom/brep/bricks.h:28](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bricks.h:28)

```cpp
  double worth = 3e-5;         // if its share of the cube times its work is more than this
  int deepest = 12;            // how often the cube may be halved, at most brick::kLevels
  std::uint32_t cells = 16'000'000;  // a last limit: each of the 64 tasks gets a sixteenth of it
```
<!-- context:end -->

## Connections
- [[BrickOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104