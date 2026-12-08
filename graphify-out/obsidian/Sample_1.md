---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 118"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_118
---

# Sample

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Sample` · in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:48)

```cpp
struct Sample {
  double value = 0.0;        // field value in mm, negative inside
  double error_bound = 0.0;  // >= 0, mm; what it means depends on the status
  Vec3 gradient;             // gradient of the winning leaf, in world axes
  PatchId patch;             // the winning leaf and which of its faces
  Status status = Status::Unknown;
  friend constexpr bool operator==(const Sample&, const Sample&) = default;
};
```
<!-- context:end -->

## Connections
- [[Detail]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Status_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[error_bound]] - `defines` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[gradient_1]] - `defines` [EXTRACTED]
- [[patch_2]] - `defines` [EXTRACTED]
- [[status_3]] - `defines` [EXTRACTED]
- [[value_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_118