---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 132"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# TakePoses

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:29](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:29)

```cpp
// Hands out the next poses to score: where they start and how many. False: there are none left.
using TakePoses = std::function<bool(std::size_t& first, std::size_t& count)>;
```
<!-- context:end -->

## Connections
- [[dot-score()_1]] - `references` [EXTRACTED]
- [[brick_engine.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132