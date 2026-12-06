---
source_file: "src/step/schema.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Ent

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Ent` · in [[schema.h]] · [src/step/schema.h:22](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:22)

```cpp
enum class Ent : std::uint16_t {
#define FG_ENTITY(name, supers, attrs) name,
#define FG_CLASS(pattern, role, label)
#include "entity_table.inc"
#undef FG_ENTITY
#undef FG_CLASS
  Count,
  None = 0xFFFF
};
```
<!-- context:end -->

## Connections
- [[dot-attr()]] - `references` [EXTRACTED]
- [[dot-ent()]] - `references` [EXTRACTED]
- [[dot-find()_4]] - `references` [EXTRACTED]
- [[dot-is_a()]] - `references` [EXTRACTED]
- [[dot-offset()]] - `references` [EXTRACTED]
- [[dot-principal()]] - `references` [EXTRACTED]
- [[Attr]] - `references` [EXTRACTED]
- [[EntityInfo]] - `references` [EXTRACTED]
- [[None_1]] - `case_of` [EXTRACTED]
- [[Reader]] - `references` [EXTRACTED]
- [[Readeris()]] - `references` [EXTRACTED]
- [[Schema]] - `references` [EXTRACTED]
- [[role_1]] - `case_of` [EXTRACTED]
- [[schema.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan