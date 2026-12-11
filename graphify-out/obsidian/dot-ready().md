---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L1032"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# .ready()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::ready` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1032](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1032)

```text
  bool ready() {
    alone_ = true;
    return ready({brep::brick::placed(view_)});
  }
```
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [INFERRED]
- [[dot-load()_3]] - `calls` [EXTRACTED]
- [[dot-make()_1]] - `calls` [EXTRACTED]
- [[dot-no_solids()]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-put()_4]] - `calls` [INFERRED]
- [[dot-ready()]] - `calls` [EXTRACTED]
- [[dot-stand()]] - `calls` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[Placed_10]] - `references` [EXTRACTED]
- [[vector_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132