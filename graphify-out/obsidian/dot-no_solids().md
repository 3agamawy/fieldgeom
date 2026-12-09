---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L523"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .no_solids()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::no_solids` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:523](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:523)

```text
  // For designs alone.
  bool no_solids() { return ready(std::vector<Placed>{}); }
```
<!-- context:end -->

## Connections
- [[dot-ready()]] - `calls` [EXTRACTED]
- [[BrickEngineempty()_1]] - `calls` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131