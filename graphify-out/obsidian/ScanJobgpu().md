---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 295"
location: "L654"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# ScanJob::gpu()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanJob::gpu` · in [[engine.cpp]] · [src/api/engine.cpp:654](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:654)

```cpp
const GpuUse& ScanJob::gpu() const { return static_cast<const Impl&>(*core_).use; }
```
<!-- context:end -->

## Connections
- [[GpuUse_7]] - `references` [EXTRACTED]
- [[ScanJob]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295