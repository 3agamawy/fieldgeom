---
source_file: "src/core/json_value.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L10"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# JsonValue::get()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonValue::get` · in [[json_value.cpp]] · [src/core/json_value.cpp:10](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:10)

```cpp
const JsonValue* JsonValue::get(std::string_view name) const {
  for (const auto& member : members) {
    if (member.first == name) {
      return &member.second;
    }
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `method` [EXTRACTED]
- [[json_value.cpp]] - `contains` [EXTRACTED]
- [[string_view]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names