---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 210"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_210
---

# dot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:36](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:36)

```text
__device__ float dot(float3 a, float3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
```
<!-- context:end -->

## Connections
- [[dot-across()_1]] - `calls` [INFERRED]
- [[dot-product()_2]] - `calls` [INFERRED]
- [[float3]] - `references` [EXTRACTED]
- [[freeform_trial.cu]] - `contains` [EXTRACTED]
- [[look()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_210