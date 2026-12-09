---
source_file: "include/fieldgeom/core/json_value.h"
type: "code"
community: "Community 293"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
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
- [[max_bytes_1]] - `defines` [EXTRACTED]
- [[max_depth]] - `defines` [EXTRACTED]
- [[parse_json()]] - `references` [EXTRACTED]
- [[size_t_38]] - `references` [EXTRACTED]
- [[uint32_t_57]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293