---
source_file: "include/fieldgeom/core/job.h"
type: "code"
community: "Community 211"
location: "L11"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# JobContext

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JobContext` · in [[job.h]] · [include/fieldgeom/core/job.h:11](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/job.h:11)

```cpp
class JobContext {
 public:
  virtual ~JobContext() = default;

  // `stage` names the current step in a few words. `fraction` is the share of the whole job that
  // is done, from 0 to 1. May be called often. Implementations must be cheap and thread-safe.
  virtual void report(std::string_view stage, double fraction) = 0;

  // True once the job has been asked to stop. Work must poll this and return early.
  virtual bool cancelled() const = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-Builder()_1]] - `references` [EXTRACTED]
- [[dot-Builder()_2]] - `references` [EXTRACTED]
- [[dot-Cutter()]] - `references` [EXTRACTED]
- [[dot-Field()]] - `references` [EXTRACTED]
- [[dot-Parser()_1]] - `references` [EXTRACTED]
- [[dot-Share()_1]] - `references` [EXTRACTED]
- [[dot-cancelled()]] - `method` [EXTRACTED]
- [[dot-import()_3]] - `references` [EXTRACTED]
- [[dot-import()_2]] - `references` [EXTRACTED]
- [[dot-prepare()]] - `references` [EXTRACTED]
- [[dot-read()_4]] - `references` [EXTRACTED]
- [[dot-report()]] - `method` [EXTRACTED]
- [[dot-run()_1]] - `references` [EXTRACTED]
- [[dot-simulate()_1]] - `references` [EXTRACTED]
- [[dot-~JobContext()]] - `method` [EXTRACTED]
- [[Builder_4]] - `references` [EXTRACTED]
- [[Builder]] - `references` [EXTRACTED]
- [[Cutter]] - `references` [EXTRACTED]
- [[Field]] - `references` [EXTRACTED]
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - `implements` [INFERRED]
- [[JobCore]] - `inherits` [EXTRACTED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `implements` [EXTRACTED]
- [[NullJobContext]] - `inherits` [EXTRACTED]
- [[Parser_1]] - `references` [EXTRACTED]
- [[Reader]] - `references` [EXTRACTED]
- [[ReaderReader()]] - `references` [EXTRACTED]
- [[RecordingJob]] - `inherits` [EXTRACTED]
- [[Share]] - `inherits` [EXTRACTED]
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - `references` [INFERRED]
- [[TEST()_47]] - `references` [EXTRACTED]
- [[Watched]] - `inherits` [EXTRACTED]
- [[build_scene()]] - `references` [EXTRACTED]
- [[clearance()]] - `references` [EXTRACTED]
- [[cut_at_faces()]] - `references` [EXTRACTED]
- [[descend()]] - `references` [EXTRACTED]
- [[dfm()]] - `references` [EXTRACTED]
- [[direct_view()]] - `references` [EXTRACTED]
- [[export_mesh()]] - `references` [EXTRACTED]
- [[extract()]] - `references` [EXTRACTED]
- [[find_ends()]] - `references` [EXTRACTED]
- [[follow()_1]] - `references` [EXTRACTED]
- [[free_ways()]] - `references` [EXTRACTED]
- [[job.h]] - `contains` [EXTRACTED]
- [[make()]] - `references` [EXTRACTED]
- [[null_job_context()]] - `references` [EXTRACTED]
- [[parse_exchange_file()]] - `references` [EXTRACTED]
- [[reach()]] - `references` [EXTRACTED]
- [[read()_5]] - `references` [EXTRACTED]
- [[refill()_1]] - `references` [EXTRACTED]
- [[refill()]] - `references` [EXTRACTED]
- [[shape_scene()]] - `references` [EXTRACTED]
- [[surface_cells()]] - `references` [EXTRACTED]
- [[thin_walls()]] - `references` [EXTRACTED]
- [[witnesses()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211