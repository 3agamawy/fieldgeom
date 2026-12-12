---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 440"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_440
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:42](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:42)

```cpp
constexpr const char* to_string(Relation r) {
  switch (r) {
    case Relation::Unknown:
      return "unknown";
    case Relation::Apart:
      return "apart";
    case Relation::Touching:
      return "touching";
    case Relation::Cutting:
      return "cutting";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[Relation_1]] - `references` [EXTRACTED]
- [[dfm.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_440