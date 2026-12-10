---
source_file: "src/api/formula_evaluator.h"
type: "code"
community: "Community 148"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_148
---

# FormulaEvaluator

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::FormulaEvaluator` · in [[formula_evaluator.h]] · [src/api/formula_evaluator.h:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.h:21)

```cpp
// The card answers what the formula is certain of. The formula in float64 is asked about the rest,
// and then, with `faces`, the faces of the design, which are worked out at that moment. When many
// points are left, the faces go to the card too.
class FormulaEvaluator final : public CardEvaluator {
 public:
  // Null, with `why`: there is no card, or the design has no such formula.
  static std::shared_ptr<FormulaEvaluator> create(std::shared_ptr<const Scene> scene,
                                                  std::shared_ptr<DesignBricks> faces,
                                                  unsigned threads,
                                                  std::shared_ptr<FormulaCard> card,
                                                  std::string& why);

  void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
            std::span<eval::Sample> out) const override;
  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override;
  std::size_t batch() const override { return std::size_t{1} << 18; }
  GpuUse use() const override;

 private:
  // Puts the formula on the card, unless it is there. The card is locked.
  bool load(std::string& why) const;

  std::shared_ptr<const Scene> scene_;
  compile::Formula formula_;
  std::shared_ptr<FormulaCard> card_;
  std::uint64_t id_ = 0;
  std::unique_ptr<eval::Evaluator> reference_;
  unsigned threads_ = 1;
  std::shared_ptr<DesignBricks> faces_;
  mutable std::unique_ptr<eval::Evaluator> exact_;  // once it is needed
  mutable std::size_t waited_ = 0;                  // points left over so far
  mutable std::mutex mutex_;
  mutable GpuUse use_;
};
```
<!-- context:end -->

## Connections
- [[dot-batch()_1]] - `method` [EXTRACTED]
- [[dot-create()_1]] - `method` [EXTRACTED]
- [[dot-eval()]] - `method` [EXTRACTED]
- [[dot-load()_1]] - `method` [EXTRACTED]
- [[dot-range()]] - `method` [EXTRACTED]
- [[dot-use()_2]] - `method` [EXTRACTED]
- [[CardEvaluator]] - `inherits` [EXTRACTED]
- [[DesignBricks]] - `references` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[Formula_16]] - `references` [EXTRACTED]
- [[FormulaCard]] - `references` [EXTRACTED]
- [[FormulaEvaluatoruse()]] - `method` [EXTRACTED]
- [[GpuUse_3]] - `references` [EXTRACTED]
- [[Scene_8]] - `references` [EXTRACTED]
- [[card__1]] - `defines` [EXTRACTED]
- [[exact__1]] - `defines` [EXTRACTED]
- [[faces__2]] - `defines` [EXTRACTED]
- [[formula_]] - `defines` [EXTRACTED]
- [[formula_evaluator.h]] - `contains` [EXTRACTED]
- [[id_]] - `defines` [EXTRACTED]
- [[mutex_3]] - `references` [EXTRACTED]
- [[mutex__4]] - `defines` [EXTRACTED]
- [[reference_]] - `defines` [EXTRACTED]
- [[scene__1]] - `defines` [EXTRACTED]
- [[shared_ptr_10]] - `references` [EXTRACTED]
- [[size_t_11]] - `references` [EXTRACTED]
- [[threads__2]] - `defines` [EXTRACTED]
- [[uint64_t_8]] - `references` [EXTRACTED]
- [[unique_ptr_4]] - `references` [EXTRACTED]
- [[waited_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_148