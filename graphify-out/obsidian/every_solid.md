---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 119"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_119
---

# every_solid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:75)

```cpp
  // A solid that is certainly farther than another one is not asked: it changes no bit of the
  // answer. true: every solid is asked, to check that.
  bool every_solid = false;
```
<!-- context:end -->

## Connections
- [[EvalOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_119