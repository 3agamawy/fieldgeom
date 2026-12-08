---
source_file: "include/fieldgeom/core/json_value.h"
type: "code"
community: "Community 110"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_110
---

# members

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.h]] · [include/fieldgeom/core/json_value.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/json_value.h:27)

```cpp
  std::string text;              // String, as UTF-8
  std::vector<JsonValue> items;  // Array
  std::vector<std::pair<std::string, JsonValue>> members;  // Object, in the order of the text
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_110