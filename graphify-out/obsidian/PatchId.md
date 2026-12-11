---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 57"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# PatchId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::PatchId` · in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:41)

```cpp
// Which surface a result belongs to: the node that owns it, the node's own face number, and the
// placement (an index into Program::instances).
struct PatchId {
  std::uint64_t node = 0;
  std::uint32_t face = 0;
  std::uint32_t instance = 0;
  friend constexpr bool operator==(const PatchId&, const PatchId&) = default;
};
```
<!-- context:end -->

## Connections
- [[1. Face ID and tool-role provenance record]] - `references` [INFERRED]
- [[dot-key()_2]] - `references` [EXTRACTED]
- [[dot-list()_3]] - `references` [EXTRACTED]
- [[All steps in order]] - `references` [INFERRED]
- [[Closest]] - `references` [EXTRACTED]
- [[Crossing_1]] - `references` [EXTRACTED]
- [[MotionScore]] - `references` [EXTRACTED]
- [[P2. B-rep to field, with slices (build step 2)]] - `references` [INFERRED]
- [[PatchTable]] - `references` [EXTRACTED]
- [[PatchTableindex()]] - `references` [EXTRACTED]
- [[Sample_1]] - `references` [EXTRACTED]
- [[Sheet]] - `references` [EXTRACTED]
- [[Surface_2]] - `references` [EXTRACTED]
- [[Watch]] - `references` [EXTRACTED]
- [[describe()_2]] - `references` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[face_30]] - `defines` [EXTRACTED]
- [[face_json()]] - `references` [EXTRACTED]
- [[instance_3]] - `defines` [EXTRACTED]
- [[key()_1]] - `references` [EXTRACTED]
- [[node_22]] - `defines` [EXTRACTED]
- [[patch_json()]] - `references` [EXTRACTED]
- [[put()_2]] - `references` [EXTRACTED]
- [[to_model()]] - `references` [EXTRACTED]
- [[uint32_t_40]] - `references` [EXTRACTED]
- [[uint64_t_41]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57