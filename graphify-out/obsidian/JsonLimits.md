---
source_file: "include/fieldgeom/core/json_value.h"
type: "code"
community: "STEP Attribute Names"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# JsonLimits

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonLimits` · in [[json_value.h]] · [include/fieldgeom/core/json_value.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/json_value.h:40)

```cpp
struct JsonLimits {
  std::size_t max_bytes = std::size_t{64} << 20;
  std::uint32_t max_depth = 64;  // arrays and objects inside each other
};
```
<!-- context:end -->

## Connections
- [[dot-Parser()]] - `references` [EXTRACTED]
- [[Parser]] - `references` [EXTRACTED]
- [[json_value.h]] - `contains` [EXTRACTED]
- [[max_bytes]] - `defines` [EXTRACTED]
- [[max_depth]] - `defines` [EXTRACTED]
- [[parse_json()]] - `references` [EXTRACTED]
- [[size_t]] - `references` [EXTRACTED]
- [[uint32_t]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names