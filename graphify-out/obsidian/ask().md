---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 223"
location: "L189"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_223
---

# ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:189](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:189)

```text
__global__ void ask(View view, const double* points, Answer* out, unsigned count) {
  const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < count) {
    out[i] = brep::brick::lookup(view, points[3 * i], points[3 * i + 1], points[3 * i + 2]);
  }
}
```
<!-- context:end -->

## Connections
- [[Answer]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_223