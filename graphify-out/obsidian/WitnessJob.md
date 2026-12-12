---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 384"
location: "L240"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_384
---

# WitnessJob

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::WitnessJob` · in [[engine.h]] · [include/fieldgeom/api/engine.h:240](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:240)

```cpp
class WitnessJob final : public Job {
 public:
  // After wait(): the cache. Null unless the job succeeded. One without points says why.
  std::shared_ptr<const view::WitnessCache> cache() const;
  // After wait(): what a refill did. done == false: the cache was made from nothing.
  const view::Refilled& refilled() const;
  std::span<const Box3> dirty() const;  // after wait(): where a refill looked
  double seconds() const;               // after wait()
  const GpuUse& gpu() const;            // after wait()

 private:
  friend class Engine;
  struct Impl;
  explicit WitnessJob(std::unique_ptr<Impl> impl);
};
```
<!-- context:end -->

## Connections
- [[dot-cache()]] - `method` [EXTRACTED]
- [[dot-dirty()]] - `method` [EXTRACTED]
- [[dot-gpu()_4]] - `method` [EXTRACTED]
- [[dot-refilled()]] - `method` [EXTRACTED]
- [[dot-seconds()]] - `method` [EXTRACTED]
- [[Enginewitnesses()]] - `references` [EXTRACTED]
- [[Job]] - `inherits` [EXTRACTED]
- [[Points_1]] - `references` [EXTRACTED]
- [[WitnessJobcache()]] - `method` [EXTRACTED]
- [[WitnessJobdirty()]] - `method` [EXTRACTED]
- [[WitnessJobgpu()]] - `method` [EXTRACTED]
- [[WitnessJobrefilled()]] - `method` [EXTRACTED]
- [[WitnessJobseconds()]] - `method` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_384