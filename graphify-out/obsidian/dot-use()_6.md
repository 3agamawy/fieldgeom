---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L830"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .use()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::use` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:830](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:830)

```text
  // The card of this engine, for the thread that asks.
  void use() { run_.check(cudaSetDevice(device_)); }
```
<!-- context:end -->

## Connections
- [[dot-Engine()]] - `calls` [EXTRACTED]
- [[dot-check()]] - `calls` [INFERRED]
- [[dot-copy()_3]] - `calls` [EXTRACTED]
- [[dot-designs()_1]] - `calls` [EXTRACTED]
- [[dot-evaluate()_2]] - `calls` [EXTRACTED]
- [[dot-keep()_2]] - `calls` [EXTRACTED]
- [[dot-score()_1]] - `calls` [EXTRACTED]
- [[dot-swap()_1]] - `calls` [EXTRACTED]
- [[dot-~Engine()]] - `calls` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131