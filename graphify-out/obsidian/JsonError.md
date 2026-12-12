---
source_file: "include/fieldgeom/core/json_value.h"
type: "code"
community: "Community 110"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_110
---

# JsonError

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonError` · in [[json_value.h]] · [include/fieldgeom/core/json_value.h:43](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/json_value.h:43)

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
- [[message]] - `defines` [EXTRACTED]
- [[parse_json()]] - `references` [EXTRACTED]
- [[string_138]] - `references` [EXTRACTED]
- [[uint32_t_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_110