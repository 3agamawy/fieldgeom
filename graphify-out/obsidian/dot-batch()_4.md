---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 211"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# .batch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Evaluator::batch` · in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:86](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:86)

```cpp
  // How many points to ask for at once, so that a caller can look up in between.
  virtual std::size_t batch() const { return 8192; }
```
<!-- context:end -->

## Connections
- [[dot-batch()_2]] - `calls` [INFERRED]
- [[Evaluator]] - `method` [EXTRACTED]
- [[size_t_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211