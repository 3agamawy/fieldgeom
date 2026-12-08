---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 124"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_124
---

# GpuEvaluator

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuEvaluator` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:18](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:18)

```cpp
// Answers points on the card where EvalOptions::within_mm allows it. The reference answers the
// rest: what the card cannot certify, or not well enough.
class GpuEvaluator final : public eval::Evaluator {
 public:
  // Null, with `why`: there is no card, or the field is not made of closed solids in their places.
  static std::shared_ptr<GpuEvaluator> create(std::shared_ptr<const compile::Program> program,
                                              unsigned threads, std::string& why);
  ~GpuEvaluator() override;

  void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
            std::span<eval::Sample> out) const override;
  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override;
  std::size_t batch() const override;

  GpuUse use() const;  // since it was made

 private:
  GpuEvaluator();
  struct Impl;
  std::unique_ptr<Impl> impl_;
};
```
<!-- context:end -->

## Connections
- [[dot-batch()]] - `method` [EXTRACTED]
- [[dot-create()_1]] - `method` [EXTRACTED]
- [[dot-eval()]] - `method` [EXTRACTED]
- [[dot-get()_1]] - `references` [EXTRACTED]
- [[dot-range()]] - `method` [EXTRACTED]
- [[dot-use()]] - `method` [EXTRACTED]
- [[Chosen]] - `references` [EXTRACTED]
- [[Evaluator]] - `inherits` [EXTRACTED]
- [[GpuEvaluatorbatch()]] - `method` [EXTRACTED]
- [[GpuKeeper]] - `references` [EXTRACTED]
- [[Impl]] - `references` [EXTRACTED]
- [[gpu_evaluator.h]] - `contains` [EXTRACTED]
- [[impl_]] - `defines` [EXTRACTED]
- [[unique_ptr_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_124