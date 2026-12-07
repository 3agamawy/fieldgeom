---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L123"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .check()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::check` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:123](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:123)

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
- [[dot-fail()_5]] - `calls` [EXTRACTED]
- [[dot-grow()_2]] - `calls` [INFERRED]
- [[dot-make()]] - `calls` [INFERRED]
- [[dot-operator=()_4]] - `calls` [EXTRACTED]
- [[dot-put()_2]] - `calls` [EXTRACTED]
- [[dot-ready()]] - `calls` [INFERRED]
- [[dot-take()_2]] - `calls` [EXTRACTED]
- [[OnCard]] - `method` [EXTRACTED]
- [[cudaError_t]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190