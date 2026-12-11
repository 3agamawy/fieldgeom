---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 82"
location: "L427"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_82
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Again::add` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:427](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:427)

```text
  __device__ void add(unsigned i) const { list[atomicAdd(count, 1U)] = i; }
```
<!-- context:end -->

## Connections
- [[Again]] - `method` [EXTRACTED]
- [[ask()_5]] - `calls` [INFERRED]
- [[look_at_designs()]] - `calls` [INFERRED]
- [[score_poses()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_82