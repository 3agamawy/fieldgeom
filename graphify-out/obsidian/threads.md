---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 104"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# threads

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks.h]] · [include/fieldgeom/brep/bricks.h:29](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bricks.h:29)

```cpp
  int deepest = 12;            // how often the cube may be halved, at most brick::kLevels
  std::uint32_t cells = 16'000'000;  // a last limit: each of the 64 tasks gets a sixteenth of it
  unsigned threads = 1;
```
<!-- context:end -->

## Connections
- [[BrickOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104