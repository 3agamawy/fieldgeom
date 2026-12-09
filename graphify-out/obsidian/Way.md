---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 249"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# Way

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Way` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:56)

```cpp
// What a job wants of a design. It makes no difference for an import.
enum class Way {
  Formula,  // the formula alone
  Exact,    // the formula, and its faces for what that is not certain of
  Faces     // the faces alone
};
```
<!-- context:end -->

## Connections
- [[dot-Chosen()]] - `references` [EXTRACTED]
- [[dot-draw()]] - `references` [EXTRACTED]
- [[dot-get()_3]] - `references` [EXTRACTED]
- [[Exact_4]] - `case_of` [EXTRACTED]
- [[Faces_6]] - `case_of` [EXTRACTED]
- [[Formula_10]] - `case_of` [EXTRACTED]
- [[gpu_evaluator.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249