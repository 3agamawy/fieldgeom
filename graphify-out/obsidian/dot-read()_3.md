---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L109"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::read` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:109](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:109)

```text
  template <class T>
  T read(const T* at) {
    return copy(at, 1)[0];
  }
```
<!-- context:end -->

## Connections
- [[dot-copy()_3]] - `calls` [EXTRACTED]
- [[OnCard]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190