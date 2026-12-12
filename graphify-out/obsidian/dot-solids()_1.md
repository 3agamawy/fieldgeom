---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L1031"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# .solids()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::solids` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1031](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1031)

```text
  Solids solids() const { return {view_, placed_.data(), places_, designs_.data()}; }
```
<!-- context:end -->

## Connections
- [[dot-evaluate()_2]] - `calls` [EXTRACTED]
- [[dot-score()_1]] - `calls` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[Solids]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132