---
source_file: "src/boundary/curves.h"
type: "code"
community: "Community 278"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# Split

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Split` · in [[curves.h]] · [src/boundary/curves.h:72](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.h:72)

```cpp
struct Split {
  double t = 0.0;
  double slope = 0.0;  // how steeply the curve passes through, 0 to 1
};
```
<!-- context:end -->

## Connections
- [[MemoryImpl]] - `references` [EXTRACTED]
- [[crossings()_2]] - `references` [EXTRACTED]
- [[curves.h]] - `contains` [EXTRACTED]
- [[slope_1]] - `defines` [EXTRACTED]
- [[t_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278