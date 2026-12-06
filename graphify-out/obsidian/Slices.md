---
source_file: "apps/fg/view.h"
type: "code"
community: "Community 144"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_144
---

# Slices

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::cli::Slices` · in [[view.h]] · [apps/fg/view.h:43](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.h:43)

```cpp
struct Slices {
  std::string note;  // when there are none: why
  std::vector<Slice> list;
};
```
<!-- context:end -->

## Connections
- [[Slice]] - `references` [EXTRACTED]
- [[TEST()_4]] - `references` [EXTRACTED]
- [[evaluate_slices()]] - `references` [EXTRACTED]
- [[list_1]] - `defines` [EXTRACTED]
- [[note_1]] - `defines` [EXTRACTED]
- [[plan_slices()]] - `references` [EXTRACTED]
- [[string_13]] - `references` [EXTRACTED]
- [[vector_18]] - `references` [EXTRACTED]
- [[view.h]] - `contains` [EXTRACTED]
- [[view_slices_json()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_144