---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 129"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_129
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
- [[Sample_1]] - `references` [EXTRACTED]
- [[describe()_3]] - `references` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[face_4]] - `defines` [EXTRACTED]
- [[instance_2]] - `defines` [EXTRACTED]
- [[node_2]] - `defines` [EXTRACTED]
- [[put()]] - `references` [EXTRACTED]
- [[uint32_t_5]] - `references` [EXTRACTED]
- [[uint64_t_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_129