---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 121"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_121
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
- [[describe()_1]] - `references` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[face_6]] - `defines` [EXTRACTED]
- [[instance_1]] - `defines` [EXTRACTED]
- [[node_5]] - `defines` [EXTRACTED]
- [[put()]] - `references` [EXTRACTED]
- [[uint32_t_5]] - `references` [EXTRACTED]
- [[uint64_t_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_121