---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L294"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# .empty()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::empty` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:294](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:294)

```text
  void empty() {
    for (const auto& [bytes, p] : kept_) {
      cudaFree(p);
      live_ -= bytes;
    }
    kept_.clear();
  }
```
<!-- context:end -->

## Connections
- [[dot-make()_1]] - `calls` [INFERRED]
- [[dot-ok()_1]] - `calls` [EXTRACTED]
- [[dot-stretch()_2]] - `calls` [EXTRACTED]
- [[dot-swap()_1]] - `calls` [EXTRACTED]
- [[dot-take()_5]] - `calls` [EXTRACTED]
- [[dot-~OnCard()]] - `calls` [EXTRACTED]
- [[OnCard]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132