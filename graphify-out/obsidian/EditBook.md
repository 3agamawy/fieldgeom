---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 141"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# EditBook

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::EditBook` · in [[edit.h]] · [include/fieldgeom/feature/edit.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:75)

```cpp
struct EditBook {
  std::vector<EditedRound> edits;
  // The node that stands for each edited solid now: the last wrap above it.
  std::map<std::uint64_t, graph::NodeId> top;
  friend bool operator==(const EditBook&, const EditBook&) = default;
};
```
<!-- context:end -->

## Connections
- [[Document]] - `references` [EXTRACTED]
- [[Documentpush()]] - `references` [EXTRACTED]
- [[EditPlan]] - `references` [EXTRACTED]
- [[EditedRound]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[edit.h]] - `contains` [EXTRACTED]
- [[edits]] - `defines` [EXTRACTED]
- [[find_edit()]] - `references` [EXTRACTED]
- [[map_4]] - `references` [EXTRACTED]
- [[plan_edit()]] - `references` [EXTRACTED]
- [[status()]] - `references` [EXTRACTED]
- [[top]] - `defines` [EXTRACTED]
- [[uint64_t_12]] - `references` [EXTRACTED]
- [[vector_20]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141