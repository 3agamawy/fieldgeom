---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 136"
location: "L1091"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_136
---

# devices()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1091](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1091)

```text
int devices() {
  int count = 0;
  return cudaGetDeviceCount(&count) == cudaSuccess ? count : 0;
}
```
<!-- context:end -->

## Connections
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[card_there()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_136