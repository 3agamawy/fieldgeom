---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 118"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_118
---

# patch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:50)

```cpp
  double error_bound = 0.0;  // >= 0, mm; what it means depends on the status
  Vec3 gradient;             // gradient of the winning leaf, in world axes
  PatchId patch;             // the winning leaf and which of its faces
```
<!-- context:end -->

## Connections
- [[Sample_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_118