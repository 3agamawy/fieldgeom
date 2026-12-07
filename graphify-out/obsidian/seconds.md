---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 218"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_218
---

# seconds

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:57)

```cpp
  std::size_t open = 0;   // poses with a ball that only the reference can answer
  std::size_t asked = 0;  // those it was asked about, because they can change a score
  double seconds = 0.0;   // in all
```
<!-- context:end -->

## Connections
- [[ScoreReport]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_218