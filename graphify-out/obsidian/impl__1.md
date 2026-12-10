---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 325"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_325
---

# impl_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:59)

```cpp
  std::unique_ptr<Impl> impl_;
```

Defined at [src/api/gpu_evaluator.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:46):

```cpp
struct GpuEvaluator::Impl {
  std::shared_ptr<const compile::Program> program;
  std::unique_ptr<eval::Evaluator> reference;
  mutable std::unique_ptr<gpu::BrickEngine> card;
  std::vector<std::uint32_t> leaf;  // of each place
  double slack = 0.0;               // what the gaps of the files add to any bound: the largest
  // One solid: what its gaps add at each place instead (docs/specs/P2.md, section 14). Null with
  // several, which may be near each other's gaps.
  std::shared_ptr<const brep::FaceSet> alone;
  Frame3 alone_at;
  mutable std::mutex mutex;
  mutable GpuUse use;
  // When the card cannot hold the bricks of the one solid at once (plans/VIEWER_FIXES.md, item 4):
  // the whole of them here, and the parts of space that go to the card one after the other.
  std::shared_ptr<const brep::Bricks> whole;
  int level = 0;
  std::size_t parts = 0;
  mutable std::size_t shown = 0;  // the part on the card. `parts`: none
  std::size_t limit = gpu::kNoLimit;
  unsigned threads = 1;
};
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `references` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[FaceSet_14]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[GpuEvaluator]] - `defines` [EXTRACTED]
- [[GpuUse_5]] - `references` [EXTRACTED]
- [[GpuUse_6]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[alone]] - `defines` [EXTRACTED]
- [[alone_at]] - `defines` [EXTRACTED]
- [[card]] - `defines` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[leaf_15]] - `defines` [EXTRACTED]
- [[level_3]] - `defines` [EXTRACTED]
- [[limit_1]] - `defines` [EXTRACTED]
- [[mutex_14]] - `defines` [EXTRACTED]
- [[mutex_8]] - `references` [EXTRACTED]
- [[parts_5]] - `defines` [EXTRACTED]
- [[program_7]] - `defines` [EXTRACTED]
- [[reference_2]] - `defines` [EXTRACTED]
- [[shared_ptr_16]] - `references` [EXTRACTED]
- [[shown_1]] - `defines` [EXTRACTED]
- [[size_t_20]] - `references` [EXTRACTED]
- [[size_t_21]] - `references` [EXTRACTED]
- [[slack_3]] - `defines` [EXTRACTED]
- [[threads_3]] - `defines` [EXTRACTED]
- [[uint32_t_61]] - `references` [EXTRACTED]
- [[unique_ptr_12]] - `references` [EXTRACTED]
- [[use_2]] - `defines` [EXTRACTED]
- [[vector_82]] - `references` [EXTRACTED]
- [[whole]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_325