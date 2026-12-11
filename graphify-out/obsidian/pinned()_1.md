---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L1161"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# pinned()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1161](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1161)

```text
void* pinned(std::size_t bytes) {
  void* p = nullptr;
  return cudaMallocHost(&p, bytes) == cudaSuccess ? p : nullptr;
}
```
<!-- context:end -->

## Connections
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[size_t_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89