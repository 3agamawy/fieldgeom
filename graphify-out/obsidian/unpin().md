---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L764"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# unpin()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:764](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:764)

```text
void unpin(void* memory) { cudaFreeHost(memory); }
```
<!-- context:end -->

## Connections
- [[brick_engine.cu]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132