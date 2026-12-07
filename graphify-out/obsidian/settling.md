---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 218"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_218
---

# settling

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:58](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:58)

```cpp
  std::size_t asked = 0;  // those it was asked about, because they can change a score
  double seconds = 0.0;   // in all
  double settling = 0.0;  // of that, asking the reference
```
<!-- context:end -->

## Connections
- [[ScoreReport]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_218