---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 217"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# Evaluator

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Evaluator` · in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:77](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:77)

```cpp
class Evaluator {
 public:
  virtual void eval(std::span<const Vec3> points, const EvalOptions& options,
                    std::span<Sample> out) const = 0;
  virtual void range(std::span<const Box3> boxes, std::span<Range> out) const = 0;
  // How many points to ask for at once, so that a caller can look up in between.
  virtual std::size_t batch() const { return 8192; }
  virtual ~Evaluator() = default;
};
```
<!-- context:end -->

## Connections
- [[dot-Builder()]] - `references` [EXTRACTED]
- [[dot-Field()]] - `references` [EXTRACTED]
- [[dot-batch()_1]] - `method` [EXTRACTED]
- [[dot-eval()_2]] - `method` [EXTRACTED]
- [[dot-range()_1]] - `method` [EXTRACTED]
- [[dot-~Evaluator()]] - `method` [EXTRACTED]
- [[Chosen]] - `references` [EXTRACTED]
- [[DesignEvaluator]] - `inherits` [EXTRACTED]
- [[Field]] - `references` [EXTRACTED]
- [[GpuEvaluator]] - `inherits` [EXTRACTED]
- [[Reference]] - `inherits` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[extract()]] - `references` [EXTRACTED]
- [[impl_]] - `references` [EXTRACTED]
- [[make_reference_evaluator()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217