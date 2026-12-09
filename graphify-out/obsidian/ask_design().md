---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 287"
location: "L283"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_287
---

# ask_design()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:283](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:283)

```text
template <prim::formula::Look kLook>
__global__ __launch_bounds__(256, 2) void ask_design(const Formula* designs, unsigned design, const double* points,
                           prim::formula::Answer* out, unsigned count) {
  const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < count) {
    const Formula view = designs[design];
    const double* p = points + 3 * i;
    out[i] = prim::formula::evaluate<kLook>(view, prim::formula::point(view, p[0], p[1], p[2]));
  }
}
```
<!-- context:end -->

## Connections
- [[Answer_8]] - `references` [EXTRACTED]
- [[Formula_11]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_287