---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 142"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# CardBudget

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::CardBudget` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:70](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:70)

```cpp
// The memory the bricks of all scenes of an engine share (EngineConfig::gpu_memory).
class CardBudget {
 public:
  // `given`: EngineConfig::gpu_memory. 0: learnt now.
  explicit CardBudget(std::uint64_t given);
  MemoryUse use() const;
  // What the next scene may take: what is left less a quarter of the whole, kept for smaller
  // files, or all that is left once no more than that quarter is.
  std::uint64_t share() const;
  void take(const void* who, std::uint64_t bytes);
  void give_back(const void* who);
  // Held while a scene's bricks are made, so that each sees what those before it took.
  std::mutex building;

 private:
  std::uint64_t allowed_ = 0;
  std::string from_;
  mutable std::mutex mutex_;
  std::vector<std::pair<const void*, std::uint64_t>> taken_;
};
```
<!-- context:end -->

## Connections
- [[dot-DesignBricks()]] - `references` [EXTRACTED]
- [[dot-give_back()]] - `method` [EXTRACTED]
- [[dot-share()]] - `method` [EXTRACTED]
- [[dot-take()_1]] - `method` [EXTRACTED]
- [[dot-use()]] - `method` [EXTRACTED]
- [[DesignBricks]] - `references` [EXTRACTED]
- [[GpuKeeper]] - `references` [EXTRACTED]
- [[allowed_]] - `defines` [EXTRACTED]
- [[building]] - `defines` [EXTRACTED]
- [[from__1]] - `defines` [EXTRACTED]
- [[gpu_evaluator.h]] - `contains` [EXTRACTED]
- [[mutex_2]] - `references` [EXTRACTED]
- [[mutex__1]] - `defines` [EXTRACTED]
- [[pair_3]] - `references` [EXTRACTED]
- [[string_87]] - `references` [EXTRACTED]
- [[taken_]] - `defines` [EXTRACTED]
- [[uint64_t_9]] - `references` [EXTRACTED]
- [[vector_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142