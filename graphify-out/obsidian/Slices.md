---
source_file: "apps/fg/view.h"
type: "code"
community: "Community 148"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_148
---

# Slices

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::cli::Slices` · in [[view.h]] · [apps/fg/view.h:44](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.h:44)

```cpp
struct Slices {
  std::string note;  // when there are none: why
  std::vector<Slice> list;
};
```
<!-- context:end -->

## Connections
- [[Slice]] - `references` [EXTRACTED]
- [[TEST()_5]] - `references` [EXTRACTED]
- [[evaluate_slices()]] - `references` [EXTRACTED]
- [[list_1]] - `defines` [EXTRACTED]
- [[note_2]] - `defines` [EXTRACTED]
- [[plan_slices()]] - `references` [EXTRACTED]
- [[string_17]] - `references` [EXTRACTED]
- [[vector_24]] - `references` [EXTRACTED]
- [[view.h]] - `contains` [EXTRACTED]
- [[view_slices_json()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_148