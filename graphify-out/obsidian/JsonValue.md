---
source_file: "include/fieldgeom/core/json_value.h"
type: "code"
community: "Community 97"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_97
---

# JsonValue

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonValue` · in [[json_value.h]] · [include/fieldgeom/core/json_value.h:20](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/json_value.h:20)

```cpp
struct JsonValue {
  enum class Type : std::uint8_t { Null, Bool, Number, String, Array, Object };
  Type type = Type::Null;
  bool flag = false;                // Bool
  double number = 0.0;              // Number
  bool is_count = false;            // Number: written as plain digits that fit 64 bits, as an id is
  std::uint64_t count = 0;          // the digits, when is_count
  std::string text;                 // String, as UTF-8
  std::vector<JsonValue> items;     // Array
  std::vector<JsonMember> members;  // Object, in the order of the text
  std::uint32_t line = 0;           // where the value starts, from 1

  // The member of an object with this name, or null.
  const JsonValue* get(std::string_view name) const;
};
```
<!-- context:end -->

## Connections
- [[dot-array()]] - `references` [EXTRACTED]
- [[dot-curvature()]] - `references` [INFERRED]
- [[dot-datum()]] - `references` [EXTRACTED]
- [[dot-dfm()_1]] - `references` [INFERRED]
- [[dot-direct()]] - `references` [INFERRED]
- [[dot-document()]] - `references` [EXTRACTED]
- [[dot-edit()_1]] - `references` [EXTRACTED]
- [[dot-edit()_2]] - `references` [INFERRED]
- [[dot-feature()]] - `references` [EXTRACTED]
- [[dot-get()]] - `method` [EXTRACTED]
- [[dot-id()]] - `references` [EXTRACTED]
- [[dot-known()_1]] - `references` [EXTRACTED]
- [[dot-listed()]] - `references` [EXTRACTED]
- [[dot-member()]] - `references` [EXTRACTED]
- [[dot-meta()]] - `references` [EXTRACTED]
- [[dot-node()]] - `references` [EXTRACTED]
- [[dot-number()_3]] - `references` [EXTRACTED]
- [[dot-object()]] - `references` [EXTRACTED]
- [[dot-param()]] - `references` [EXTRACTED]
- [[dot-pick()]] - `references` [INFERRED]
- [[dot-probe()_3]] - `references` [EXTRACTED]
- [[dot-probe()_4]] - `references` [INFERRED]
- [[dot-read()_2]] - `references` [EXTRACTED]
- [[dot-round_at()]] - `references` [EXTRACTED]
- [[dot-same()_1]] - `references` [EXTRACTED]
- [[dot-scalars()]] - `references` [EXTRACTED]
- [[dot-set()_3]] - `references` [INFERRED]
- [[dot-slice()]] - `references` [INFERRED]
- [[dot-small()]] - `references` [EXTRACTED]
- [[dot-surface()_6]] - `references` [INFERRED]
- [[dot-value()_1]] - `references` [EXTRACTED]
- [[dot-witnesses()_1]] - `references` [INFERRED]
- [[JsonMember]] - `references` [EXTRACTED]
- [[JsonValueget()]] - `method` [EXTRACTED]
- [[TEST()_6]] - `references` [INFERRED]
- [[Type]] - `defines` [EXTRACTED]
- [[Unpacked]] - `references` [EXTRACTED]
- [[add_motion()]] - `references` [EXTRACTED]
- [[body_of()]] - `references` [EXTRACTED]
- [[count_21]] - `defines` [EXTRACTED]
- [[crossings()_1]] - `references` [EXTRACTED]
- [[flag_1]] - `defines` [EXTRACTED]
- [[is_count]] - `defines` [EXTRACTED]
- [[items]] - `defines` [EXTRACTED]
- [[json_value.h]] - `contains` [EXTRACTED]
- [[line_9]] - `defines` [EXTRACTED]
- [[list()]] - `references` [EXTRACTED]
- [[members]] - `defines` [EXTRACTED]
- [[number_4]] - `defines` [EXTRACTED]
- [[number()_10]] - `references` [EXTRACTED]
- [[number()_2]] - `references` [EXTRACTED]
- [[number()_9]] - `references` [EXTRACTED]
- [[number_or()]] - `references` [EXTRACTED]
- [[numbers()]] - `references` [EXTRACTED]
- [[parse()]] - `references` [EXTRACTED]
- [[parse_json()]] - `references` [EXTRACTED]
- [[parsed()]] - `references` [EXTRACTED]
- [[patch_from_json()]] - `references` [EXTRACTED]
- [[place_of()]] - `references` [EXTRACTED]
- [[simulate()_1]] - `references` [INFERRED]
- [[string_138]] - `references` [EXTRACTED]
- [[text_4]] - `defines` [EXTRACTED]
- [[uint32_t_3]] - `references` [EXTRACTED]
- [[uint64_t_72]] - `references` [EXTRACTED]
- [[vec()]] - `references` [EXTRACTED]
- [[vector_153]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_97