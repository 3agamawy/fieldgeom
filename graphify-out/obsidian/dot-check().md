---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L129"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .check()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::check` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:129](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:129)

```text
  void check(cudaError_t e) {
    if (e != cudaSuccess) {
      fail(cudaGetErrorString(e));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-copy()_3]] - `calls` [EXTRACTED]
- [[dot-evaluate()_2]] - `calls` [INFERRED]
- [[dot-fail()_6]] - `calls` [EXTRACTED]
- [[dot-grow()_2]] - `calls` [INFERRED]
- [[dot-in_pieces()]] - `calls` [INFERRED]
- [[dot-make()]] - `calls` [INFERRED]
- [[dot-operator=()_4]] - `calls` [EXTRACTED]
- [[dot-put()_3]] - `calls` [EXTRACTED]
- [[dot-ready()]] - `calls` [INFERRED]
- [[dot-score()_1]] - `calls` [INFERRED]
- [[dot-take()_4]] - `calls` [EXTRACTED]
- [[dot-use()_2]] - `calls` [INFERRED]
- [[OnCard]] - `method` [EXTRACTED]
- [[cudaError_t]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131