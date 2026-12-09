---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 286"
location: "L370"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_286
---

# ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:370](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:370)

```text
__global__ void ask(View v, const double4* points, Answer* out, int n) {
  const int i = int(blockIdx.x * blockDim.x + threadIdx.x);
  if (i < n) {
    out[i] = answer(v, points[i]);
  }
}
```
<!-- context:end -->

## Connections
- [[View_2]] - `references` [EXTRACTED]
- [[answer()]] - `calls` [EXTRACTED]
- [[double4]] - `references` [EXTRACTED]
- [[freeform_trial.cu]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_286