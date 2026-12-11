---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 118"
location: "L28"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_118
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:28](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:28)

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
- [[Graphvalidate()]] - `calls` [INFERRED]
- [[Status_1]] - `references` [EXTRACTED]
- [[TEST()_41]] - `calls` [INFERRED]
- [[compare()_2]] - `calls` [INFERRED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[main()_3]] - `calls` [INFERRED]
- [[probe()_1]] - `calls` [INFERRED]
- [[surface_text()]] - `calls` [INFERRED]
- [[view_json()]] - `calls` [INFERRED]
- [[view_slices_json()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_118