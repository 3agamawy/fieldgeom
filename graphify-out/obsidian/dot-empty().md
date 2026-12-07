---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .empty()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::OnCard::empty` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:166](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:166)

```text
  void empty() {
    for (const auto& [bytes, p] : kept_) {
      cudaFree(p);
    }
    kept_.clear();
  }
```
<!-- context:end -->

## Connections
- [[dot-make()]] - `calls` [INFERRED]
- [[dot-ok()_1]] - `calls` [EXTRACTED]
- [[dot-take()_2]] - `calls` [EXTRACTED]
- [[dot-~OnCard()]] - `calls` [EXTRACTED]
- [[OnCard]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190