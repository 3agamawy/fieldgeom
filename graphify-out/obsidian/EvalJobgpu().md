---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 167"
location: "L337"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_167
---

# EvalJob::gpu()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::EvalJob::gpu` · in [[engine.cpp]] · [src/api/engine.cpp:337](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:337)

```cpp
const GpuUse& EvalJob::gpu() const { return static_cast<const Impl&>(*core_).use; }
```
<!-- context:end -->

## Connections
- [[EvalJob]] - `method` [EXTRACTED]
- [[GpuUse_6]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_167