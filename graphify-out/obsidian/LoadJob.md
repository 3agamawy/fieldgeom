---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Product Readiness and Identity"
location: "L82"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# LoadJob

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::LoadJob` · in [[engine.h]] · [include/fieldgeom/api/engine.h:82](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:82)

```cpp
// Reading a model and turning it into its field.
class LoadJob final : public Job {
 public:
  // After wait(): the scene. Null unless the job succeeded. A scene whose file holds nothing
  // that can be evaluated is still a scene: its diagnostics say why it has no program.
  std::shared_ptr<const Scene> scene() const;

 private:
  friend class Engine;
  struct Impl;
  explicit LoadJob(std::unique_ptr<Impl> impl);
};
```
<!-- context:end -->

## Connections
- [[dot-scene()]] - `method` [EXTRACTED]
- [[Engineload()]] - `references` [EXTRACTED]
- [[Engineload_file()]] - `references` [EXTRACTED]
- [[F9 jobs are typed (ImportJob, LoadJob, EvalJob) and give their result only after success; interface 0.2.0]] - `rationale_for` [INFERRED]
- [[Job]] - `inherits` [EXTRACTED]
- [[LoadJobscene()]] - `method` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[load_model()]] - `references` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity