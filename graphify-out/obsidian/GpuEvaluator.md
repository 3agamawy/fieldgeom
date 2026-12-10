---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 310"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_310
---

# GpuEvaluator

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuEvaluator` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:30)

```cpp
// Answers points on the card where EvalOptions::within_mm allows it. The reference answers the
// rest: what the card cannot certify, or not well enough.
class GpuEvaluator final : public CardEvaluator {
 public:
  // Null, with `why`: there is no card, or the field is not made of closed solids in their places.
  // `memory`: the bytes the card may take, 0 for what it has free. When they were too few,
  // `needed` (if given) says how many it would need at least.
  static std::shared_ptr<GpuEvaluator> create(std::shared_ptr<const compile::Program> program,
                                              unsigned threads, std::string& why,
                                              std::uint64_t memory = 0,
                                              std::uint64_t* needed = nullptr);
  ~GpuEvaluator() override;

  void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
            std::span<eval::Sample> out) const override;
  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override;
  std::size_t batch() const override;

  GpuUse use() const override;

 private:
  static std::shared_ptr<GpuEvaluator> make(std::shared_ptr<const compile::Program> program,
                                            unsigned threads, std::string& why,
                                            std::uint64_t memory, std::uint64_t& needed);
  static std::shared_ptr<GpuEvaluator> in_parts(std::shared_ptr<const compile::Program> program,
                                                const brep::BrickOptions& options,
                                                std::size_t limit, std::string& why,
                                                std::uint64_t& needed);
  void by_parts(std::span<const Vec3> points, std::span<brep::brick::Answer> out) const;
  GpuEvaluator();
  struct Impl;
  std::unique_ptr<Impl> impl_;
};
```
<!-- context:end -->

## Connections
- [[dot-batch()]] - `method` [EXTRACTED]
- [[dot-by_parts()]] - `method` [EXTRACTED]
- [[dot-create()_2]] - `method` [EXTRACTED]
- [[dot-eval()_1]] - `method` [EXTRACTED]
- [[dot-eval()]] - `references` [INFERRED]
- [[dot-get()_1]] - `references` [EXTRACTED]
- [[dot-in_parts()]] - `method` [EXTRACTED]
- [[dot-made()]] - `references` [EXTRACTED]
- [[dot-make()]] - `method` [EXTRACTED]
- [[dot-range()_1]] - `method` [EXTRACTED]
- [[dot-use()_3]] - `method` [EXTRACTED]
- [[CardEvaluator]] - `inherits` [EXTRACTED]
- [[DesignBricks]] - `references` [EXTRACTED]
- [[GpuEvaluatorbatch()]] - `method` [EXTRACTED]
- [[GpuEvaluatoruse()]] - `method` [EXTRACTED]
- [[Impl_3]] - `references` [EXTRACTED]
- [[Impl_4]] - `references` [EXTRACTED]
- [[gpu_evaluator.h]] - `contains` [EXTRACTED]
- [[impl__1]] - `defines` [EXTRACTED]
- [[unique_ptr_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_310