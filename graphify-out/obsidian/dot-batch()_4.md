---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 211"
location: "L84"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_211
---

# .batch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Evaluator::batch` · in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:84](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:84)

```cpp
  // How many points to ask for at once, so that a caller can look up in between.
  virtual std::size_t batch() const { return 8192; }
```
<!-- context:end -->

## Connections
- [[dot-batch()_2]] - `calls` [INFERRED]
- [[Evaluator]] - `method` [EXTRACTED]
- [[ask()_1]] - `calls` [INFERRED]
- [[ask()_2]] - `calls` [INFERRED]
- [[descend()]] - `calls` [INFERRED]
- [[direct_view()]] - `calls` [INFERRED]
- [[make()]] - `calls` [INFERRED]
- [[size_t_29]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_211