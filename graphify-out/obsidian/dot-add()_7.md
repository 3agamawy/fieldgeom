---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L212"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_132
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Again::add` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:212](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:212)

```text
  __device__ void add(unsigned i) const { list[atomicAdd(count, 1U)] = i; }
```
<!-- context:end -->

## Connections
- [[Again]] - `method` [EXTRACTED]
- [[ask()_1]] - `calls` [INFERRED]
- [[score_poses()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_132