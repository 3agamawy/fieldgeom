---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 104"
location: "L209"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_104
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Again::add` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:209](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:209)

```text
  __device__ void add(unsigned i) const { list[atomicAdd(count, 1U)] = i; }
```
<!-- context:end -->

## Connections
- [[Again]] - `method` [EXTRACTED]
- [[ask()]] - `calls` [INFERRED]
- [[score_poses()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_104