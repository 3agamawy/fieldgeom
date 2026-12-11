---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 118"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_118
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:27)

```cpp
constexpr const char* to_string(Status s) {
  switch (s) {
    case Status::Certified:
      return "certified";
    case Status::BoundOnly:
      return "bound-only";
    case Status::Unknown:
      return "unknown";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[Status_1]] - `references` [EXTRACTED]
- [[TEST()_35]] - `calls` [INFERRED]
- [[evaluator.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_118