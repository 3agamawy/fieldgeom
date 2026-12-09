---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L152"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_131
---

# .check()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::check` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:152](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:152)

```text
  void check(cudaError_t e) {
    if (e != cudaSuccess) {
      fail(cudaGetErrorString(e));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-copy()_4]] - `calls` [EXTRACTED]
- [[dot-designs()_1]] - `calls` [INFERRED]
- [[dot-evaluate()_2]] - `calls` [INFERRED]
- [[dot-fail()_6]] - `calls` [EXTRACTED]
- [[dot-grow()_5]] - `calls` [INFERRED]
- [[dot-in_pieces()]] - `calls` [INFERRED]
- [[dot-make()_1]] - `calls` [INFERRED]
- [[dot-operator=()_5]] - `calls` [EXTRACTED]
- [[dot-put()_4]] - `calls` [EXTRACTED]
- [[dot-ready()]] - `calls` [INFERRED]
- [[dot-score()_1]] - `calls` [INFERRED]
- [[dot-take()_5]] - `calls` [EXTRACTED]
- [[dot-use()_6]] - `calls` [INFERRED]
- [[OnCard]] - `method` [EXTRACTED]
- [[cudaError_t]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_131