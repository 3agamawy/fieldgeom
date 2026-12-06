---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 106"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_106
---

# .eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Evaluator::eval` · in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:75)

```cpp
  virtual void eval(std::span<const Vec3> points, const EvalOptions& options,
                    std::span<Sample> out) const = 0;
```
<!-- context:end -->

## Connections
- [[dot-run()_4]] - `calls` [INFERRED]
- [[Evaluator]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_106