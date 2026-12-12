---
source_file: "include/fieldgeom/core/json_value.h"
type: "code"
community: "Community 97"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_97
---

# text

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.h]] · [include/fieldgeom/core/json_value.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/json_value.h:27)

```cpp
  bool is_count = false;            // Number: written as plain digits that fit 64 bits, as an id is
  std::uint64_t count = 0;          // the digits, when is_count
  std::string text;                 // String, as UTF-8
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_97