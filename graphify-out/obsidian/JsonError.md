---
source_file: "include/fieldgeom/core/json_value.h"
type: "code"
community: "Community 141"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# JsonError

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonError` · in [[json_value.h]] · [include/fieldgeom/core/json_value.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/json_value.h:34)

```cpp
struct JsonError {
  std::uint32_t line = 0;    // from 1
  std::uint32_t column = 0;  // in bytes, from 1
  std::string message;
};
```
<!-- context:end -->

## Connections
- [[dot-Parser()]] - `references` [EXTRACTED]
- [[Parser]] - `references` [EXTRACTED]
- [[column]] - `defines` [EXTRACTED]
- [[json_value.h]] - `contains` [EXTRACTED]
- [[line_2]] - `defines` [EXTRACTED]
- [[message_1]] - `defines` [EXTRACTED]
- [[parse_json()]] - `references` [EXTRACTED]
- [[string_19]] - `references` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141