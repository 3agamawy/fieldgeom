---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 141"
location: "L82"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# EditPlan

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::EditPlan` · in [[edit.h]] · [include/fieldgeom/feature/edit.h:82](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:82)

```cpp
struct EditPlan {
  bool ok = false;
  std::string why;                       // refused: why
  std::vector<graph::Command> commands;  // one entry of the history
  std::string label;                     // of that entry
  EditBook book;                         // the book once the commands are applied
};
```
<!-- context:end -->

## Connections
- [[Command]] - `references` [EXTRACTED]
- [[EditBook]] - `references` [EXTRACTED]
- [[book]] - `defines` [EXTRACTED]
- [[commands]] - `defines` [EXTRACTED]
- [[edit.h]] - `contains` [EXTRACTED]
- [[label_2]] - `defines` [EXTRACTED]
- [[ok_1]] - `defines` [EXTRACTED]
- [[plan_edit()]] - `references` [EXTRACTED]
- [[refuse()]] - `references` [EXTRACTED]
- [[string_21]] - `references` [EXTRACTED]
- [[vector_20]] - `references` [EXTRACTED]
- [[why_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141