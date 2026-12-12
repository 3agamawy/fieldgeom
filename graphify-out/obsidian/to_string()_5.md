---
source_file: "include/fieldgeom/eval/budget.h"
type: "code"
community: "Community 369"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_369
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget.h]] · [include/fieldgeom/eval/budget.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/budget.h:45)

```cpp
constexpr const char* to_string(Origin o) {
  return o == Origin::Fast ? "fast" : o == Origin::Reference ? "reference" : "not done";
}
```
<!-- context:end -->

## Connections
- [[Missing]] - `references` [EXTRACTED]
- [[Origin]] - `references` [EXTRACTED]
- [[budget.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_369