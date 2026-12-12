---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 222"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_222
---

# Body

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::dfm::Body` · in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:30)

```cpp
// A shape with the evaluator that answers for it.
struct Body {
  const compile::Program* program = nullptr;
  const eval::Evaluator* evaluator = nullptr;
};
```
<!-- context:end -->

## Connections
- [[Evaluator]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[dfm.h]] - `contains` [EXTRACTED]
- [[evaluator_2]] - `defines` [EXTRACTED]
- [[program_6]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_222