---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# .~Engine()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:38)

```text
  ~Engine() override {
    for (void* p : {static_cast<void*>(grid_), static_cast<void*>(nodes_),
                    static_cast<void*>(cells_), static_cast<void*>(words_),
                    static_cast<void*>(points_), static_cast<void*>(answers_)}) {
      cudaFree(p);
    }
  }
```
<!-- context:end -->

## Connections
- [[Engine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190