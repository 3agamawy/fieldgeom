---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Parser"
location: "L137"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Parser
---

# ParseLimits

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ParseLimits` · in [[part21.h]] · [include/fieldgeom/step/part21.h:137](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:137)

```cpp
struct ParseLimits {
  std::uint32_t max_nesting = 64;  // lists inside lists
};
```
<!-- context:end -->

## Connections
- [[dot-Parser()]] - `references` [EXTRACTED]
- [[Parser]] - `references` [EXTRACTED]
- [[max_nesting]] - `defines` [EXTRACTED]
- [[parse_exchange_file()]] - `references` [EXTRACTED]
- [[part21.h]] - `contains` [EXTRACTED]
- [[uint32_t_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Parser