---
source_file: "src/step/schema.h"
type: "code"
community: "Community 10"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_10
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
- [[array_2]] - `references` [EXTRACTED]
- [[attrs_1]] - `defines` [EXTRACTED]
- [[label]] - `defines` [EXTRACTED]
- [[layout]] - `defines` [EXTRACTED]
- [[name]] - `defines` [EXTRACTED]
- [[pair_1]] - `references` [EXTRACTED]
- [[role_2]] - `defines` [EXTRACTED]
- [[schema.h]] - `contains` [EXTRACTED]
- [[string_view_35]] - `references` [EXTRACTED]
- [[supers]] - `defines` [EXTRACTED]
- [[uint16_t_2]] - `references` [EXTRACTED]
- [[uint64_t]] - `references` [EXTRACTED]
- [[vector_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_10