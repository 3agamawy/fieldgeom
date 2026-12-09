---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 287"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_287
---

# step()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:38)

```text
template <class F>
__global__ void step(F f, unsigned from, unsigned n) {
  const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < n) {
    f(from + i);
  }
}
```
<!-- context:end -->

## Connections
- [[Engine]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_287