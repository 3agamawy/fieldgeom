---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 197"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_197
---

# GpuUse

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuUse` · in [[engine.h]] · [include/fieldgeom/api/engine.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:51)

```cpp
// What the graphics card did for a job.
struct GpuUse {
  bool used = false;
  std::string why;           // not used, or it failed on the way: why
  std::string device;        // its name
  double preparing = 0.0;    // seconds to bring the solids there, when this job had to
  std::uint64_t points = 0;  // points it was asked about
  std::uint64_t left = 0;    // those the processor answered, because the card could not
  double asking = 0.0;       // seconds that took
  // The parts of space the bricks were cut into, because the card could not hold them all at
  // once: 1 when it could. They go to the card one after the other.
  std::uint32_t groups = 0;
  std::uint64_t memory = 0;  // bytes the bricks and their tables take there, all parts together
};
```
<!-- context:end -->

## Connections
- [[3 (A). The page says what the GPU did]] - `references` [INFERRED]
- [[4 (B). A part never loses the whole GPU for lack of memory]] - `references` [INFERRED]
- [[FormulaEvaluator]] - `references` [EXTRACTED]
- [[FormulaEvaluatoruse()]] - `references` [EXTRACTED]
- [[asking]] - `defines` [EXTRACTED]
- [[device_1]] - `defines` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[groups]] - `defines` [EXTRACTED]
- [[left_1]] - `defines` [EXTRACTED]
- [[memory_4]] - `defines` [EXTRACTED]
- [[points_8]] - `defines` [EXTRACTED]
- [[preparing_1]] - `defines` [EXTRACTED]
- [[string_102]] - `references` [EXTRACTED]
- [[uint32_t_37]] - `references` [EXTRACTED]
- [[uint64_t_44]] - `references` [EXTRACTED]
- [[used_1]] - `defines` [EXTRACTED]
- [[why_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_197