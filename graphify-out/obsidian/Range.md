---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 363"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_363
---

# Range

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Range` · in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:57)

```cpp
struct Range {
  double lo = 0.0;  // lo <= f(x) <= hi for every x in the box
  double hi = 0.0;
};
```
<!-- context:end -->

## Connections
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[hi_20]] - `defines` [EXTRACTED]
- [[lo_21]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_363