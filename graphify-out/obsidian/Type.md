---
source_file: "include/fieldgeom/core/json_value.h"
type: "code"
community: "Community 18"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_18
---

# Type

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonValue::Type` · in [[json_value.h]] · [include/fieldgeom/core/json_value.h:21](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/json_value.h:21)

```cpp
  enum class Type : std::uint8_t { Null, Bool, Number, String, Array, Object };
```
<!-- context:end -->

## Connections
- [[dot-member()]] - `references` [EXTRACTED]
- [[Array_14]] - `case_of` [EXTRACTED]
- [[Bool]] - `case_of` [EXTRACTED]
- [[JsonValue]] - `defines` [EXTRACTED]
- [[Null]] - `case_of` [EXTRACTED]
- [[Number]] - `case_of` [EXTRACTED]
- [[Object]] - `case_of` [EXTRACTED]
- [[String_146]] - `case_of` [EXTRACTED]
- [[type_name()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_18