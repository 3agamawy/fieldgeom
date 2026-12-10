---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 277"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_277
---

# cross()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:37](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:37)

```text
__device__ float3 cross(float3 a, float3 b) {
  return make_float3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
```
<!-- context:end -->

## Connections
- [[dot-place()_2]] - `calls` [INFERRED]
- [[float3]] - `references` [EXTRACTED]
- [[freeform_trial.cu]] - `contains` [EXTRACTED]
- [[look()_1]] - `calls` [EXTRACTED]
- [[make_runs()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_277