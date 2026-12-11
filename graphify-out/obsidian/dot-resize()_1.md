---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L138"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .resize()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::Array::resize` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:138](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:138)

```text
    T* resize(std::size_t n) {
      if (n > room_) {
        drop();
        take(n, n);
      }
      return data_;
    }
```
<!-- context:end -->

## Connections
- [[dot-drop()_1]] - `calls` [EXTRACTED]
- [[dot-take()_4]] - `calls` [EXTRACTED]
- [[Array]] - `method` [EXTRACTED]
- [[size_t_55]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89