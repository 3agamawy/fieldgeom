---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 110"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_110
---

# gpu_evaluator.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/api/gpu_evaluator.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h) · 51 lines

Recent commits:

- 2026-12-07 · `2f4425a7` · Engine: the GPU answers where an error is allowed, and draws the surface

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The field of a scene on the graphics card (docs/reports/STEP5.md, stage 3).
```

> [!abstract]- Full source (51 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The field of a scene on the graphics card (docs/reports/STEP5.md, stage 3).
> #pragma once
>
> #include <memory>
> #include <mutex>
> #include <string>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace fg::api {
>
> // Answers points on the card where EvalOptions::within_mm allows it. The reference answers the
> // rest: what the card cannot certify, or not well enough.
> class GpuEvaluator final : public eval::Evaluator {
>  public:
>   // Null, with `why`: there is no card, or the field is not made of closed solids in their places.
>   static std::shared_ptr<GpuEvaluator> create(std::shared_ptr<const compile::Program> program,
>                                               unsigned threads, std::string& why);
>   ~GpuEvaluator() override;
>
>   void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
>             std::span<eval::Sample> out) const override;
>   void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override;
>   std::size_t batch() const override;
>
>   GpuUse use() const;  // since it was made
>
>  private:
>   GpuEvaluator();
>   struct Impl;
>   std::unique_ptr<Impl> impl_;
> };
>
> // The evaluator of the scene that was asked about last, so that the next job on it need not prepare
> // it again.
> struct GpuKeeper {
>   std::shared_ptr<GpuEvaluator> get(const std::shared_ptr<const compile::Program>& program,
>                                     unsigned threads, std::string& why);
>
>  private:
>   std::mutex mutex_;
>   std::shared_ptr<const compile::Program> program_;
>   std::shared_ptr<GpuEvaluator> evaluator_;
>   std::string why_;
> };
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[GpuEvaluator]] - `contains` [EXTRACTED]
- [[GpuKeeper]] - `contains` [EXTRACTED]
- [[engine.cpp]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `imports` [EXTRACTED]
- [[memory_1]] - `imports` [EXTRACTED]
- [[mutex_6]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[string_87]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_110