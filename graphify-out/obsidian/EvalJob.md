---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 167"
location: "L167"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_167
---

# EvalJob

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::EvalJob` · in [[engine.h]] · [include/fieldgeom/api/engine.h:167](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:167)

```cpp
// Evaluating a batch of points on a scene.
class EvalJob final : public Job {
 public:
  // After wait(): one sample per point, in the order of the points. Empty unless the job
  // succeeded.
  std::span<const eval::Sample> samples() const;
  const GpuUse& gpu() const;  // after wait()

 private:
  friend class Engine;
  struct Impl;
  explicit EvalJob(std::unique_ptr<Impl> impl);
};
```
<!-- context:end -->

## Connections
- [[dot-gpu()_1]] - `method` [EXTRACTED]
- [[dot-samples()]] - `method` [EXTRACTED]
- [[Engineevaluate()]] - `references` [EXTRACTED]
- [[EvalJobgpu()]] - `method` [EXTRACTED]
- [[EvalJobsamples()]] - `method` [EXTRACTED]
- [[F9 jobs are typed (ImportJob, LoadJob, EvalJob) and give their result only after success; interface 0.2.0]] - `rationale_for` [INFERRED]
- [[Job]] - `inherits` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_167