---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L406"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .ready()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::ready` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:406](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:406)

```text
  bool ready() {
    cudaDeviceProp device{};
    run_.check(cudaGetDeviceProperties(&device, device_));
    name_ = device.name;
    points_.resize(kBatch);
    answers_.resize(kBatch);
    return run_.ok();
  }
```
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [INFERRED]
- [[dot-load()_1]] - `calls` [EXTRACTED]
- [[dot-make()]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[Engine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190