---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L910"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# devices()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:910](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:910)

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

#graphify/code #graphify/EXTRACTED #community/Community_131