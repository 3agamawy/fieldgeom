---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 72"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_72
---

# GpuUse

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuUse` · in [[engine.h]] · [include/fieldgeom/api/engine.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:48)

```cpp
// What the graphics card did for a job.
struct GpuUse {
  bool used = false;
  std::string why;           // not used, or it failed on the way: why
  std::string device;        // its name
  double preparing = 0.0;    // seconds to bring the solids there, when this job had to
  std::uint64_t points = 0;  // points it was asked about
  std::uint64_t left = 0;    // those the reference answered, because the card could not
  double asking = 0.0;       // seconds that took
};
```
<!-- context:end -->

## Connections
- [[dot-Chosen()]] - `references` [EXTRACTED]
- [[dot-report()_1]] - `references` [EXTRACTED]
- [[3 (A). The page says what the GPU did]] - `references` [INFERRED]
- [[4 (B). A part never loses the whole GPU for lack of memory]] - `references` [INFERRED]
- [[Chosen]] - `references` [EXTRACTED]
- [[EvalJobImpl]] - `references` [EXTRACTED]
- [[EvalJobgpu()]] - `references` [EXTRACTED]
- [[FormulaEvaluator]] - `references` [EXTRACTED]
- [[FormulaEvaluatoruse()]] - `references` [EXTRACTED]
- [[GpuEvaluatoruse()]] - `references` [EXTRACTED]
- [[SurfaceJobImpl]] - `references` [EXTRACTED]
- [[SurfaceJobgpu()]] - `references` [EXTRACTED]
- [[asking]] - `defines` [EXTRACTED]
- [[device_1]] - `defines` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[gpu_json()]] - `references` [EXTRACTED]
- [[impl__1]] - `references` [EXTRACTED]
- [[left_3]] - `defines` [EXTRACTED]
- [[points_20]] - `defines` [EXTRACTED]
- [[preparing_1]] - `defines` [EXTRACTED]
- [[slice_pack()]] - `references` [EXTRACTED]
- [[string_93]] - `references` [EXTRACTED]
- [[surface_pack()]] - `references` [EXTRACTED]
- [[uint64_t_36]] - `references` [EXTRACTED]
- [[used_5]] - `defines` [EXTRACTED]
- [[why_6]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_72