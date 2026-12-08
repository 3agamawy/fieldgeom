---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 104"
location: "L238"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# ask_design()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:238](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:238)

```text
__global__ void ask_design(const Formula* designs, unsigned design, const double* points,
                           prim::formula::Answer* out, unsigned count) {
  const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < count) {
    const Formula view = designs[design];
    const double* p = points + 3 * i;
    out[i] = evaluate(view, prim::formula::point(view, p[0], p[1], p[2]));
  }
}
```
<!-- context:end -->

## Connections
- [[dot-evaluate()_2]] - `calls` [EXTRACTED]
- [[Answer_2]] - `references` [EXTRACTED]
- [[Formula_2]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104