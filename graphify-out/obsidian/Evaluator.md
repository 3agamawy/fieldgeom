---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 241"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_241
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
- [[dot-Builder()_2]] - `references` [EXTRACTED]
- [[dot-Cutter()]] - `references` [EXTRACTED]
- [[dot-Field()]] - `references` [EXTRACTED]
- [[dot-SlowOnOneSide()]] - `references` [EXTRACTED]
- [[dot-batch()_3]] - `method` [EXTRACTED]
- [[dot-eval()_3]] - `method` [EXTRACTED]
- [[dot-range()_2]] - `method` [EXTRACTED]
- [[dot-~Evaluator()]] - `method` [EXTRACTED]
- [[CardEvaluator]] - `inherits` [EXTRACTED]
- [[Chosen]] - `references` [EXTRACTED]
- [[Cutter]] - `references` [EXTRACTED]
- [[DesignEvaluator]] - `inherits` [EXTRACTED]
- [[Field]] - `references` [EXTRACTED]
- [[FormulaEvaluator]] - `references` [EXTRACTED]
- [[Reference]] - `inherits` [EXTRACTED]
- [[SlowOnOneSide]] - `references` [EXTRACTED]
- [[cut_at_faces()]] - `references` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[extract()]] - `references` [EXTRACTED]
- [[impl__1]] - `references` [EXTRACTED]
- [[make_reference_evaluator()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_241