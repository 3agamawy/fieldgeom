---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 200"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_200
---

# .create()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuEvaluator::create` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:35)

```cpp
  // Null, with `why`: there is no card, or the field is not made of closed solids in their places.
  // `memory`: the bytes the card may take, 0 for what it has free. When they were too few,
  // `needed` (if given) says how many it would need at least.
  static std::shared_ptr<GpuEvaluator> create(std::shared_ptr<const compile::Program> program,
                                              unsigned threads, std::string& why,
                                              std::uint64_t memory = 0,
                                              std::uint64_t* needed = nullptr);
```

Defined at [src/api/gpu_evaluator.cpp:197](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:197):

```cpp
std::shared_ptr<GpuEvaluator> GpuEvaluator::create(std::shared_ptr<const compile::Program> program,
                                                   unsigned threads, std::string& why,
                                                   std::uint64_t memory, std::uint64_t* needed) {
  std::uint64_t need = 0;
  const auto out = make(std::move(program), threads, why, memory, need);
  if (needed != nullptr) *needed = out == nullptr ? need : 0;
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-make()]] - `calls` [INFERRED]
- [[GpuEvaluator]] - `method` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_17]] - `references` [EXTRACTED]
- [[string_38]] - `references` [EXTRACTED]
- [[uint64_t_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_200