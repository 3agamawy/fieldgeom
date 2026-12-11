---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 221"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_221
---

# within_mm

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:72](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:72)

```cpp
  // Above 0: a certified value may be off by up to this, on top of what the gaps of the file
  // allow. An engine with a graphics card then answers there (api::EngineConfig), and the bound
  // it states holds both. 0: the answers are those of the reference.
  double within_mm = 0.0;
```
<!-- context:end -->

## Connections
- [[EvalOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_221