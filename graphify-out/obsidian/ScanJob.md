---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 295"
location: "L265"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# ScanJob

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanJob` · in [[engine.h]] · [include/fieldgeom/api/engine.h:265](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:265)

```cpp
class ScanJob final : public Job {
 public:
  std::span<const eval::Sample> samples() const;  // after wait(): one per point of the mesh
  const ScanReport& report() const;               // after wait()
  const io::TriangleMesh& mesh() const;
  std::shared_ptr<const view::WitnessCache> points() const;  // after wait(): the ones used
  const GpuUse& gpu() const;                                 // after wait()

 private:
  friend class Engine;
  struct Impl;
  explicit ScanJob(std::unique_ptr<Impl> impl);
};
```
<!-- context:end -->

## Connections
- [[dot-gpu()_2]] - `method` [EXTRACTED]
- [[dot-mesh()]] - `method` [EXTRACTED]
- [[dot-points()]] - `method` [EXTRACTED]
- [[dot-report()_2]] - `method` [EXTRACTED]
- [[dot-samples()_1]] - `method` [EXTRACTED]
- [[Enginescan()]] - `references` [EXTRACTED]
- [[Job]] - `inherits` [EXTRACTED]
- [[ScanJobgpu()]] - `method` [EXTRACTED]
- [[ScanJobmesh()]] - `method` [EXTRACTED]
- [[ScanJobpoints()]] - `method` [EXTRACTED]
- [[ScanJobreport()]] - `method` [EXTRACTED]
- [[ScanJobsamples()]] - `method` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295