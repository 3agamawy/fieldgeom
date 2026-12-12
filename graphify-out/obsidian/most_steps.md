---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 429"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_429
---

# most_steps

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.h]] · [include/fieldgeom/view/direct.h:91](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:91)

```cpp
  double within_mm = 0.0;  // eval::EvalOptions::within_mm, for an engine with a GPU
  bool spans = true;       // take the entry of a ray from the equations where the design allows
  std::uint32_t most_steps = 2000;  // per ray. Beyond: Hit::Open
```
<!-- context:end -->

## Connections
- [[DirectOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_429