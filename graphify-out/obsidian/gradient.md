---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 113"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_113
---

# gradient

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:51)

```cpp
  double value = 0.0;        // field value in mm, negative inside
  double error_bound = 0.0;  // >= 0, mm; what it means depends on the status
  Vec3 gradient;             // gradient of the winning leaf, in world axes
```
<!-- context:end -->

## Connections
- [[Sample_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_113