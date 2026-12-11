---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 82"
location: "L1104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_82
---

# free_memory()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1104](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1104)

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
- [[size_t_54]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_82