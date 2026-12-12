---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 384"
location: "L580"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_384
---

# WitnessJob::gpu()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::WitnessJob::gpu` · in [[engine.cpp]] · [src/api/engine.cpp:580](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:580)

```cpp
const GpuUse& WitnessJob::gpu() const { return static_cast<const Impl&>(*core_).use; }
```
<!-- context:end -->

## Connections
- [[GpuUse_7]] - `references` [EXTRACTED]
- [[WitnessJob]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_384