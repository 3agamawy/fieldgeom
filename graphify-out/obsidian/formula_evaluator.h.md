---
source_file: "src/api/formula_evaluator.h"
type: "code"
community: "Community 310"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_310
---

# formula_evaluator.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/api/formula_evaluator.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.h) · 53 lines

Recent commits:

- 2026-12-07 · `890eb22b3` · A design is answered by its formula first, and its table is made when needed

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A design on the graphics card by its formula (docs/reports/FORMULA.md). Nothing else is prepared.
```

> [!abstract]- Full source (53 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // A design on the graphics card by its formula (docs/reports/FORMULA.md). Nothing else is prepared.
> #pragma once
>
> #include <cstdint>
> #include <memory>
> #include <mutex>
> #include <string>
>
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/compile/formula.h"
> #include "fieldgeom/gpu/brick_engine.h"
> #include "gpu_evaluator.h"
>
> namespace fg::api {
>
> // The card answers what the formula is certain of. The formula in float64 is asked about the rest,
> // and then, with `faces`, the faces of the design, which are worked out at that moment. When many
> // points are left, the faces go to the card too.
> class FormulaEvaluator final : public CardEvaluator {
>  public:
>   // Null, with `why`: there is no card, or the design has no such formula.
>   static std::shared_ptr<FormulaEvaluator> create(std::shared_ptr<const Scene> scene,
>                                                   std::shared_ptr<DesignBricks> faces,
>                                                   unsigned threads,
>                                                   std::shared_ptr<FormulaCard> card,
>                                                   std::string& why);
>
>   void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
>             std::span<eval::Sample> out) const override;
>   void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override;
>   std::size_t batch() const override { return std::size_t{1} << 18; }
>   GpuUse use() const override;
>
>  private:
>   // Puts the formula on the card, unless it is there. The card is locked.
>   bool load(std::string& why) const;
>
>   std::shared_ptr<const Scene> scene_;
>   compile::Formula formula_;
>   std::shared_ptr<FormulaCard> card_;
>   std::uint64_t id_ = 0;
>   std::unique_ptr<eval::Evaluator> reference_;
>   unsigned threads_ = 1;
>   std::shared_ptr<DesignBricks> faces_;
>   mutable std::unique_ptr<eval::Evaluator> exact_;  // once it is needed
>   mutable std::size_t waited_ = 0;                  // points left over so far
>   mutable std::mutex mutex_;
>   mutable GpuUse use_;
> };
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[FormulaEvaluator]] - `contains` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[compileformula.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[formula_evaluator.cpp]] - `imports` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `imports` [EXTRACTED]
- [[gpu_evaluator.h]] - `imports` [EXTRACTED]
- [[memory_7]] - `imports` [EXTRACTED]
- [[mutex_16]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_310