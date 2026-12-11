---
source_file: "include/fieldgeom/core/json_value.h"
type: "code"
community: "Community 97"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_97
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
- [[dot-known()_1]] - `references` [EXTRACTED]
- [[dot-member()]] - `references` [EXTRACTED]
- [[dot-meta()]] - `references` [EXTRACTED]
- [[dot-node()]] - `references` [EXTRACTED]
- [[dot-number()_3]] - `references` [EXTRACTED]
- [[dot-object()]] - `references` [EXTRACTED]
- [[dot-param()]] - `references` [EXTRACTED]
- [[dot-pick()]] - `references` [INFERRED]
- [[dot-probe()_3]] - `references` [INFERRED]
- [[dot-read()_2]] - `references` [EXTRACTED]
- [[dot-scalars()]] - `references` [EXTRACTED]
- [[dot-slice()]] - `references` [INFERRED]
- [[dot-small()]] - `references` [EXTRACTED]
- [[dot-surface()_6]] - `references` [INFERRED]
- [[dot-value()_1]] - `references` [EXTRACTED]
- [[JsonValueget()]] - `method` [EXTRACTED]
- [[TEST()_7]] - `references` [INFERRED]
- [[Type]] - `defines` [EXTRACTED]
- [[Unpacked]] - `references` [EXTRACTED]
- [[add_motion()]] - `references` [EXTRACTED]
- [[body_of()]] - `references` [EXTRACTED]
- [[count_20]] - `defines` [EXTRACTED]
- [[crossings()]] - `references` [EXTRACTED]
- [[flag_1]] - `defines` [EXTRACTED]
- [[is_count]] - `defines` [EXTRACTED]
- [[items]] - `defines` [EXTRACTED]
- [[json_value.h]] - `contains` [EXTRACTED]
- [[line_8]] - `defines` [EXTRACTED]
- [[list()]] - `references` [EXTRACTED]
- [[members]] - `defines` [EXTRACTED]
- [[number_4]] - `defines` [EXTRACTED]
- [[number()_9]] - `references` [EXTRACTED]
- [[number()_2]] - `references` [EXTRACTED]
- [[number()_8]] - `references` [EXTRACTED]
- [[number_or()]] - `references` [EXTRACTED]
- [[numbers()]] - `references` [EXTRACTED]
- [[pair_10]] - `references` [EXTRACTED]
- [[parse()]] - `references` [EXTRACTED]
- [[parse_json()]] - `references` [EXTRACTED]
- [[patch_from_json()]] - `references` [EXTRACTED]
- [[place_of()]] - `references` [EXTRACTED]
- [[simulate()_1]] - `references` [INFERRED]
- [[string_21]] - `references` [EXTRACTED]
- [[text_4]] - `defines` [EXTRACTED]
- [[uint32_t_14]] - `references` [EXTRACTED]
- [[uint64_t_53]] - `references` [EXTRACTED]
- [[vec()]] - `references` [EXTRACTED]
- [[vector_128]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_97