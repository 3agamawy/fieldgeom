---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 310"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_310
---

# gpu_evaluator.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/api/gpu_evaluator.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h) · 109 lines

Recent commits:

- 2026-12-09 · `a59d23999` · Take the bricks to the GPU a part of space at a time
- 2026-12-07 · `890eb22b3` · A design is answered by its formula first, and its table is made when needed
- 2026-12-07 · `2f4425a7a` · Engine: the GPU answers where an error is allowed, and draws the surface

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The field of a scene on the graphics card (docs/reports/STEP5.md, stage 3).
```

> [!abstract]- Full source (109 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The field of a scene on the graphics card (docs/reports/STEP5.md, stage 3).
> #pragma once
>
> #include <array>
> #include <cstdint>
> #include <memory>
> #include <mutex>
> #include <string>
> #include <utility>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/gpu/brick_engine.h"
>
> namespace fg::api {
>
> // An evaluator that uses the card.
> class CardEvaluator : public eval::Evaluator {
>  public:
>   virtual GpuUse use() const = 0;  // since it was made
> };
>
> // Answers points on the card where EvalOptions::within_mm allows it. The reference answers the
> // rest: what the card cannot certify, or not well enough.
> class GpuEvaluator final : public CardEvaluator {
>  public:
>   // Null, with `why`: there is no card, or the field is not made of closed solids in their places.
>   // `memory`: the bytes the card may take (EngineConfig::gpu_memory), 0 for what it has free.
>   static std::shared_ptr<GpuEvaluator> create(std::shared_ptr<const compile::Program> program,
>                                               unsigned threads, std::string& why,
>                                               std::uint64_t memory = 0);
>   ~GpuEvaluator() override;
>
>   void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
>             std::span<eval::Sample> out) const override;
>   void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override;
>   std::size_t batch() const override;
>
>   GpuUse use() const override;
>
>  private:
>   static std::shared_ptr<GpuEvaluator> in_parts(std::shared_ptr<const compile::Program> program,
>                                                 const brep::BrickOptions& options,
>                                                 std::size_t limit, std::string& why);
>   void by_parts(std::span<const Vec3> points, std::span<brep::brick::Answer> out) const;
>   GpuEvaluator();
>   struct Impl;
>   std::unique_ptr<Impl> impl_;
> };
>
> // What a job wants of a design. It makes no difference for an import.
> enum class Way {
>   Formula,  // the formula alone
>   Exact,    // the formula, and its faces for what that is not certain of
>   Faces     // the faces alone
> };
>
> // The faces of a design on the card, made the first time somebody needs them.
> class DesignBricks {
>  public:
>   DesignBricks(std::shared_ptr<const Scene> scene, unsigned threads, std::uint64_t memory = 0)
>       : scene_(std::move(scene)), threads_(threads), memory_(memory) {}
>   std::shared_ptr<GpuEvaluator> get(std::string& why);
>   std::shared_ptr<GpuEvaluator> made() const;  // null: not yet
>
>  private:
>   std::shared_ptr<const Scene> scene_;
>   unsigned threads_;
>   std::uint64_t memory_;
>   mutable std::mutex mutex_;
>   bool tried_ = false;
>   std::shared_ptr<GpuEvaluator> made_;
>   std::string why_;
> };
>
> // The card with the formula of one design at a time, for every evaluator that uses one.
> struct FormulaCard {
>   std::mutex mutex;
>   std::shared_ptr<gpu::BrickEngine> engine;
>   std::uint64_t next = 1;
>   std::uint64_t loaded = 0;  // whose formula is there
> };
>
> // The evaluators of the scene that was asked about last, so that the next job on it need not
> // prepare it again.
> struct GpuKeeper {
>   explicit GpuKeeper(std::uint64_t memory = 0) : memory_(memory) {}
>   std::shared_ptr<CardEvaluator> get(const std::shared_ptr<const Scene>& scene, Way way,
>                                      unsigned threads, std::string& why);
>
>  private:
>   std::uint64_t memory_;  // EngineConfig::gpu_memory
>   struct Kept {
>     bool tried = false;
>     std::shared_ptr<CardEvaluator> evaluator;
>     std::string why;
>   };
>   std::mutex mutex_;
>   std::shared_ptr<const compile::Program> program_;
>   std::array<Kept, 3> kept_;
>   std::shared_ptr<DesignBricks> bricks_;
>   std::shared_ptr<FormulaCard> card_ = std::make_shared<FormulaCard>();
> };
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[Array_12]] - `imports` [EXTRACTED]
- [[CardEvaluator]] - `contains` [EXTRACTED]
- [[DesignBricks]] - `contains` [EXTRACTED]
- [[FormulaCard]] - `contains` [EXTRACTED]
- [[GpuEvaluator]] - `contains` [EXTRACTED]
- [[GpuKeeper]] - `contains` [EXTRACTED]
- [[Way]] - `contains` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[engine.cpp]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[formula_evaluator.h]] - `imports` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `imports` [EXTRACTED]
- [[memory_7]] - `imports` [EXTRACTED]
- [[mutex_16]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_310