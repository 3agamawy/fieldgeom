---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 289"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_289
---

# ScoreReport

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::ScoreReport` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:95](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:95)

```cpp
struct ScoreReport {
  std::size_t open = 0;   // poses with a ball that only the reference can answer
  std::size_t asked = 0;  // those it was asked about, because they can change a score
  double seconds = 0.0;   // in all
  double settling = 0.0;  // of that, asking the reference
};
```
<!-- context:end -->

## Connections
- [[asked_1]] - `defines` [EXTRACTED]
- [[brick_engine.h]] - `contains` [EXTRACTED]
- [[open_4]] - `defines` [EXTRACTED]
- [[score()_1]] - `references` [EXTRACTED]
- [[seconds_1]] - `defines` [EXTRACTED]
- [[settling]] - `defines` [EXTRACTED]
- [[size_t_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_289