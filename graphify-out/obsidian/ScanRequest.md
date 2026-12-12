---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 295"
location: "L258"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# ScanRequest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanRequest` · in [[engine.h]] · [include/fieldgeom/api/engine.h:258](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:258)

```cpp
// A scan against the scene (docs/specs/PHASE_1_5.md, #9): the deviation at every point of the
// scan, read out by status, and how much of each face of the part the scan shows.
struct ScanRequest {
  io::TriangleMesh mesh;      // the scan as it is compared. The caller refines it if it wants to
  eval::EvalOptions options;  // within_mm above 0 lets the GPU answer
  ScanOptions report;
  // Points of this scene's surface, when the caller has them (WitnessJob::cache). Null: made.
  std::shared_ptr<const view::WitnessCache> points;
};
```
<!-- context:end -->

## Connections
- [[Enginescan()]] - `references` [EXTRACTED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[ScanJobImpl]] - `references` [EXTRACTED]
- [[ScanOptions]] - `references` [EXTRACTED]
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[mesh_1]] - `defines` [EXTRACTED]
- [[options_5]] - `defines` [EXTRACTED]
- [[points_18]] - `defines` [EXTRACTED]
- [[report_1]] - `defines` [EXTRACTED]
- [[shared_ptr_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295