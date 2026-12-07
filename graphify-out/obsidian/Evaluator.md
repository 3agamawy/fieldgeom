---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 171"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# Evaluator

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Evaluator` · in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:73](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:73)

```cpp
class Evaluator {
 public:
  virtual void eval(std::span<const Vec3> points, const EvalOptions& options,
                    std::span<Sample> out) const = 0;
  virtual void range(std::span<const Box3> boxes, std::span<Range> out) const = 0;
  virtual ~Evaluator() = default;
};
```
<!-- context:end -->

## Connections
- [[dot-Builder()]] - `references` [EXTRACTED]
- [[dot-Field()]] - `references` [EXTRACTED]
- [[dot-eval()_1]] - `method` [EXTRACTED]
- [[dot-range()]] - `method` [EXTRACTED]
- [[dot-~Evaluator()]] - `method` [EXTRACTED]
- [[Field]] - `references` [EXTRACTED]
- [[Reference]] - `inherits` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[extract()]] - `references` [EXTRACTED]
- [[make_reference_evaluator()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171