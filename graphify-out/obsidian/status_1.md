---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 146"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# Status

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Status` · in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:26](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:26)

```cpp
enum class Status : std::uint8_t { Certified, BoundOnly, Unknown };
```
<!-- context:end -->

## Connections
- [[BoundOnly]] - `case_of` [EXTRACTED]
- [[Certified]] - `case_of` [EXTRACTED]
- [[Closest]] - `references` [EXTRACTED]
- [[Sample_1]] - `references` [EXTRACTED]
- [[Unknown_1]] - `case_of` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[put()_1]] - `references` [EXTRACTED]
- [[to_string()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146