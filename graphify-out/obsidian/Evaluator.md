---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 246"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# Evaluator

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Evaluator` · in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:78](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:78)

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
- [[dot-Field()_1]] - `references` [EXTRACTED]
- [[dot-SlowOnOneSide()]] - `references` [EXTRACTED]
- [[dot-Watch()]] - `references` [EXTRACTED]
- [[dot-batch()_4]] - `method` [EXTRACTED]
- [[dot-eval()_3]] - `method` [EXTRACTED]
- [[dot-range()_2]] - `method` [EXTRACTED]
- [[dot-~Evaluator()]] - `method` [EXTRACTED]
- [[Body]] - `references` [EXTRACTED]
- [[CardEvaluator]] - `inherits` [EXTRACTED]
- [[Chosen]] - `references` [EXTRACTED]
- [[Cutter]] - `references` [EXTRACTED]
- [[DesignEvaluator]] - `inherits` [EXTRACTED]
- [[Field]] - `references` [EXTRACTED]
- [[FormulaEvaluator]] - `references` [EXTRACTED]
- [[Part_4]] - `references` [EXTRACTED]
- [[Part_6]] - `references` [EXTRACTED]
- [[Part_5]] - `references` [EXTRACTED]
- [[Part_7]] - `references` [EXTRACTED]
- [[Planted]] - `inherits` [EXTRACTED]
- [[Reference]] - `inherits` [EXTRACTED]
- [[SlowOnOneSide]] - `references` [EXTRACTED]
- [[Watch]] - `references` [EXTRACTED]
- [[ask()_1]] - `references` [EXTRACTED]
- [[ask()_2]] - `references` [EXTRACTED]
- [[creases()]] - `references` [EXTRACTED]
- [[cut_at_faces()]] - `references` [EXTRACTED]
- [[descend()]] - `references` [EXTRACTED]
- [[direct_view()]] - `references` [EXTRACTED]
- [[evaluate_within()]] - `references` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[export_mesh()]] - `references` [EXTRACTED]
- [[extract()]] - `references` [EXTRACTED]
- [[find_ends()]] - `references` [EXTRACTED]
- [[impl__1]] - `references` [EXTRACTED]
- [[make()]] - `references` [EXTRACTED]
- [[make_reference_evaluator()]] - `references` [EXTRACTED]
- [[refill()]] - `references` [EXTRACTED]
- [[refill()_1]] - `references` [EXTRACTED]
- [[surface_cells()]] - `references` [EXTRACTED]
- [[witnesses()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246