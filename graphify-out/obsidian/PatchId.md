---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 294"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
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
- [[Closest]] - `references` [EXTRACTED]
- [[Crossing_1]] - `references` [EXTRACTED]
- [[MotionScore]] - `references` [EXTRACTED]
- [[Sample_1]] - `references` [EXTRACTED]
- [[Sheet]] - `references` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[describe()_3]] - `references` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[face_25]] - `defines` [EXTRACTED]
- [[instance_1]] - `defines` [EXTRACTED]
- [[node_11]] - `defines` [EXTRACTED]
- [[put()]] - `references` [EXTRACTED]
- [[uint32_t_51]] - `references` [EXTRACTED]
- [[uint64_t_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294