---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 196"
location: "L403"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# SurfaceJob::gpu()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::gpu` · in [[engine.cpp]] · [src/api/engine.cpp:403](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:403)

```cpp
const GpuUse& SurfaceJob::gpu() const { return static_cast<const Impl&>(*core_).use; }
```
<!-- context:end -->

## Connections
- [[GpuUse_5]] - `references` [EXTRACTED]
- [[SurfaceJob]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196