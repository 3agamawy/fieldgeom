---
source_file: "include/fieldgeom/core/json_value.h"
type: "code"
community: "STEP Attribute Names"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# line

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.h]] · [include/fieldgeom/core/json_value.h:28](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/json_value.h:28)

```cpp
  std::vector<JsonValue> items;  // Array
  std::vector<std::pair<std::string, JsonValue>> members;  // Object, in the order of the text
  std::uint32_t line = 0;                                  // where the value starts, from 1
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names