---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 194"
location: "L173"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_194
---

# SimulateJob

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SimulateJob` · in [[engine.h]] · [include/fieldgeom/api/engine.h:173](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:173)

```cpp
// Simulated motions around a part and its fixture.
class SimulateJob final : public Job {
 public:
  const SimulationResult& result() const;  // after wait(). Empty unless the job succeeded

 private:
  friend class Engine;
  struct Impl;
  explicit SimulateJob(std::unique_ptr<Impl> impl);
};
```
<!-- context:end -->

## Connections
- [[dot-result()_1]] - `method` [EXTRACTED]
- [[Enginesimulate()]] - `references` [EXTRACTED]
- [[Job]] - `inherits` [EXTRACTED]
- [[SimulateJobresult()]] - `method` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_194