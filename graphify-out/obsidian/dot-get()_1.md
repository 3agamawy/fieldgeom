---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 124"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_124
---

# .get()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuKeeper::get` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:41)

```cpp
  std::shared_ptr<GpuEvaluator> get(const std::shared_ptr<const compile::Program>& program,
                                    unsigned threads, std::string& why);
```

Defined at [src/api/gpu_evaluator.cpp:166](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:166):

```cpp
std::shared_ptr<GpuEvaluator> GpuKeeper::get(const std::shared_ptr<const compile::Program>& program,
                                             unsigned threads, std::string& why) {
  const std::lock_guard<std::mutex> lock(mutex_);
  if (program_ != program) {
    evaluator_ = nullptr;  // the room on the card first
    why_.clear();
    try {
      evaluator_ = GpuEvaluator::create(program, threads, why_);
    } catch (const std::bad_alloc&) {
      why_ = "there is not enough memory for it";  // the reference needs far less
    }
    program_ = program;
  }
  why = why_;
  return evaluator_;
}
```
<!-- context:end -->

## Connections
- [[dot-Chosen()]] - `calls` [INFERRED]
- [[dot-create()_1]] - `calls` [EXTRACTED]
- [[GpuEvaluator]] - `references` [EXTRACTED]
- [[GpuKeeper]] - `method` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[string_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_124