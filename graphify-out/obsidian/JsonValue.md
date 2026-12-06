---
source_file: "include/fieldgeom/core/json_value.h"
type: "code"
community: "STEP Attribute Names"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# JsonValue

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonValue` · in [[json_value.h]] · [include/fieldgeom/core/json_value.h:18](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/json_value.h:18)

```cpp
struct JsonValue {
  enum class Type : std::uint8_t { Null, Bool, Number, String, Array, Object };
  Type type = Type::Null;
  bool flag = false;             // Bool
  double number = 0.0;           // Number
  bool is_count = false;         // Number: written as plain digits that fit 64 bits, as an id is
  std::uint64_t count = 0;       // the digits, when is_count
  std::string text;              // String, as UTF-8
  std::vector<JsonValue> items;  // Array
  std::vector<std::pair<std::string, JsonValue>> members;  // Object, in the order of the text
  std::uint32_t line = 0;                                  // where the value starts, from 1

  // The member of an object with this name, or null.
  const JsonValue* get(std::string_view name) const;
};
```
<!-- context:end -->

## Connections
- [[dot-array()]] - `references` [EXTRACTED]
- [[dot-datum()]] - `references` [EXTRACTED]
- [[dot-document()]] - `references` [EXTRACTED]
- [[dot-feature()]] - `references` [EXTRACTED]
- [[dot-get()]] - `method` [EXTRACTED]
- [[dot-id()]] - `references` [EXTRACTED]
- [[dot-known()]] - `references` [EXTRACTED]
- [[dot-member()]] - `references` [EXTRACTED]
- [[dot-node()]] - `references` [EXTRACTED]
- [[dot-number()_2]] - `references` [EXTRACTED]
- [[dot-object()]] - `references` [EXTRACTED]
- [[dot-param()]] - `references` [EXTRACTED]
- [[dot-read()]] - `references` [EXTRACTED]
- [[dot-scalars()]] - `references` [EXTRACTED]
- [[dot-small()]] - `references` [EXTRACTED]
- [[dot-value()_1]] - `references` [EXTRACTED]
- [[JsonValueget()]] - `method` [EXTRACTED]
- [[Type]] - `defines` [EXTRACTED]
- [[count]] - `defines` [EXTRACTED]
- [[flag]] - `defines` [EXTRACTED]
- [[is_count]] - `defines` [EXTRACTED]
- [[items]] - `defines` [EXTRACTED]
- [[json_value.h]] - `contains` [EXTRACTED]
- [[line_1]] - `defines` [EXTRACTED]
- [[members]] - `defines` [EXTRACTED]
- [[number]] - `defines` [EXTRACTED]
- [[pair_3]] - `references` [EXTRACTED]
- [[parse_json()]] - `references` [EXTRACTED]
- [[string]] - `references` [EXTRACTED]
- [[text]] - `defines` [EXTRACTED]
- [[uint32_t]] - `references` [EXTRACTED]
- [[uint64_t]] - `references` [EXTRACTED]
- [[vector]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names