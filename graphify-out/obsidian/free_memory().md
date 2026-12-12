---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 136"
location: "L1105"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_136
---

# free_memory()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1105](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1105)

```text
std::size_t free_memory(int device) {
  std::size_t free = 0;
  std::size_t total = 0;
  if (cudaSetDevice(device) != cudaSuccess || cudaMemGetInfo(&free, &total) != cudaSuccess) {
    return 0;
  }
  return free;
}
```
<!-- context:end -->

## Connections
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[size_t_65]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_136