---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 141"
location: "L98"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# EditState

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::EditState` · in [[edit.h]] · [include/fieldgeom/feature/edit.h:98](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:98)

```cpp
enum class EditState : std::uint8_t { Ok, Changed, Ambiguous, Broken };
```
<!-- context:end -->

## Connections
- [[Ambiguous]] - `case_of` [EXTRACTED]
- [[Broken_1]] - `case_of` [EXTRACTED]
- [[Changed_1]] - `case_of` [EXTRACTED]
- [[Ok_2]] - `case_of` [EXTRACTED]
- [[RoundStatus]] - `references` [EXTRACTED]
- [[edit.h]] - `contains` [EXTRACTED]
- [[edit_state_name()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141