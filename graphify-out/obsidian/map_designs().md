---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 287"
location: "L293"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_287
---

# map_designs()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:293](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:293)

```text
__global__ void map_designs(const Formula* designs, prim::formula::Active* out, unsigned from,
                            unsigned count) {
  const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < count) {
    const unsigned at = from + i;
    const Formula view = designs[at / prim::formula::kMapCells];
    if (view.map != nullptr) {
      out[at] = map_cell(view, at % prim::formula::kMapCells);
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Active]] - `references` [EXTRACTED]
- [[Formula_11]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[map_cell()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_287