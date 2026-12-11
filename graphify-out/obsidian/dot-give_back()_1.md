---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L283"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .give_back()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::give_back` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:283](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:283)

```text
  void give_back(void* p, std::size_t bytes) {
    if (p == nullptr) {
      return;
    }
    if (rounded(bytes) <= kKept) {
      kept_.emplace(rounded(bytes), p);
    } else {
      cudaFree(p);
      live_ -= rounded(bytes);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-drop()_1]] - `calls` [INFERRED]
- [[dot-grow()_5]] - `calls` [INFERRED]
- [[dot-rounded()_1]] - `calls` [EXTRACTED]
- [[OnCard]] - `method` [EXTRACTED]
- [[size_t_54]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89