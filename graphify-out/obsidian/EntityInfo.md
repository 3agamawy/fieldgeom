---
source_file: "src/step/schema.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# EntityInfo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::EntityInfo` · in [[schema.h]] · [src/step/schema.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:47)

```cpp
struct EntityInfo {
  std::string_view name;
  Role role = Role::Known;  // Known, Deferred or Unsupported
  std::string_view label;   // for Deferred and Unsupported: what it is, in words
  std::vector<Ent> supers;
  std::vector<std::string_view> attrs;  // its own attributes
  // Itself and every supertype, each with the position of its first own attribute in an instance
  // that is written with one type name.
  std::vector<std::pair<Ent, std::uint16_t>> layout;
  std::array<std::uint64_t, (kEntCount + 63) / 64> ancestors{};  // bit set, itself included
};
```
<!-- context:end -->

## Connections
- [[dot-info()_4]] - `references` [EXTRACTED]
- [[Ent]] - `references` [EXTRACTED]
- [[Role]] - `references` [EXTRACTED]
- [[Schema]] - `references` [EXTRACTED]
- [[ancestors]] - `defines` [EXTRACTED]
- [[array]] - `references` [EXTRACTED]
- [[attrs_1]] - `defines` [EXTRACTED]
- [[label]] - `defines` [EXTRACTED]
- [[layout]] - `defines` [EXTRACTED]
- [[name_1]] - `defines` [EXTRACTED]
- [[pair_1]] - `references` [EXTRACTED]
- [[role_4]] - `defines` [EXTRACTED]
- [[schema.h]] - `contains` [EXTRACTED]
- [[string_view_7]] - `references` [EXTRACTED]
- [[supers]] - `defines` [EXTRACTED]
- [[uint16_t]] - `references` [EXTRACTED]
- [[uint64_t_5]] - `references` [EXTRACTED]
- [[vector_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan