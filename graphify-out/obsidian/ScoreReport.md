---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 218"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_218
---

# ScoreReport

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::ScoreReport` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:54](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:54)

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
- [[asked]] - `defines` [EXTRACTED]
- [[brick_engine.h]] - `contains` [EXTRACTED]
- [[open_4]] - `defines` [EXTRACTED]
- [[score()]] - `references` [EXTRACTED]
- [[seconds]] - `defines` [EXTRACTED]
- [[settling]] - `defines` [EXTRACTED]
- [[size_t_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_218