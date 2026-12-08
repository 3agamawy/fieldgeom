---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L375"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .make()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::make` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:375](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:375)

```text
  bool make(const brep::brick::Tables& tables, double& seconds) {
    run_.check(cudaDeviceSynchronize());
    const Clock::time_point start = Clock::now();
    build_all(run_, tables, tree_, view_);
    run_.check(cudaDeviceSynchronize());
    seconds = since(start);
    keep(tables);
    run_.empty();
    return ready();
  }
```
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [INFERRED]
- [[dot-empty()_1]] - `calls` [INFERRED]
- [[dot-keep()_2]] - `calls` [EXTRACTED]
- [[dot-ready()]] - `calls` [EXTRACTED]
- [[BrickEnginebuild()_1]] - `calls` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[Tables_2]] - `references` [EXTRACTED]
- [[build_all()]] - `calls` [INFERRED]
- [[since()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131