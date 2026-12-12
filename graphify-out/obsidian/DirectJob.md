---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 88"
location: "L215"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# DirectJob

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DirectJob` · in [[engine.h]] · [include/fieldgeom/api/engine.h:215](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:215)

```cpp
class DirectJob final : public Job {
 public:
  // After wait(): the picture. Empty unless the job succeeded. One without pixels says why.
  const view::DirectView& view() const;
  // After wait(): the coarse cells that were used, for the next picture of the same scene.
  std::shared_ptr<const view::Occupancy> occupancy() const;
  double seconds_cells() const;  // after wait(): making the coarse cells. 0 when they were given
  double seconds_rays() const;   // after wait(): the rays
  const GpuUse& gpu() const;     // after wait()

 private:
  friend class Engine;
  struct Impl;
  explicit DirectJob(std::unique_ptr<Impl> impl);
};
```
<!-- context:end -->

## Connections
- [[dot-gpu()]] - `method` [EXTRACTED]
- [[dot-occupancy()]] - `method` [EXTRACTED]
- [[dot-seconds_cells()]] - `method` [EXTRACTED]
- [[dot-seconds_rays()]] - `method` [EXTRACTED]
- [[dot-view()]] - `method` [EXTRACTED]
- [[Direct]] - `references` [EXTRACTED]
- [[DirectJobgpu()]] - `method` [EXTRACTED]
- [[DirectJoboccupancy()]] - `method` [EXTRACTED]
- [[DirectJobseconds_cells()]] - `method` [EXTRACTED]
- [[DirectJobseconds_rays()]] - `method` [EXTRACTED]
- [[DirectJobview()]] - `method` [EXTRACTED]
- [[Engineview_direct()]] - `references` [EXTRACTED]
- [[Job]] - `inherits` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88