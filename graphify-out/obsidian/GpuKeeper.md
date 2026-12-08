---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 124"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_124
---

# GpuKeeper

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuKeeper` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:40)

```cpp
// The evaluator of the scene that was asked about last, so that the next job on it need not prepare
// it again.
struct GpuKeeper {
  std::shared_ptr<GpuEvaluator> get(const std::shared_ptr<const compile::Program>& program,
                                    unsigned threads, std::string& why);

 private:
  std::mutex mutex_;
  std::shared_ptr<const compile::Program> program_;
  std::shared_ptr<GpuEvaluator> evaluator_;
  std::string why_;
};
```
<!-- context:end -->

## Connections
- [[dot-get()_1]] - `method` [EXTRACTED]
- [[GpuEvaluator]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[evaluator_]] - `defines` [EXTRACTED]
- [[gpu_evaluator.h]] - `contains` [EXTRACTED]
- [[mutex_1]] - `references` [EXTRACTED]
- [[mutex_]] - `defines` [EXTRACTED]
- [[program__1]] - `defines` [EXTRACTED]
- [[shared_ptr_4]] - `references` [EXTRACTED]
- [[string_5]] - `references` [EXTRACTED]
- [[why_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_124