---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 109"
location: "L314"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# EvalJob::gpu()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::EvalJob::gpu` · in [[engine.cpp]] · [src/api/engine.cpp:314](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:314)

```cpp
const GpuUse& EvalJob::gpu() const { return static_cast<const Impl&>(*core_).use; }
```
<!-- context:end -->

## Connections
- [[EvalJob]] - `method` [EXTRACTED]
- [[GpuUse_2]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109