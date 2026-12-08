---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 28"
location: "L158"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .give_back()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::give_back` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:158](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:158)

```text
  void give_back(void* p, std::size_t bytes) {
    if (p == nullptr) {
      return;
    }
    if (rounded(bytes) <= kKept) {
      kept_.emplace(rounded(bytes), p);
    } else {
      cudaFree(p);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-grow()_2]] - `calls` [INFERRED]
- [[dot-resize()_1]] - `calls` [INFERRED]
- [[dot-rounded()_1]] - `calls` [EXTRACTED]
- [[dot-~Array()]] - `calls` [INFERRED]
- [[OnCard]] - `method` [EXTRACTED]
- [[size_t_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28