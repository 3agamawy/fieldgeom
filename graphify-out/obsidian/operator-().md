---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 277"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_277
---

# operator-()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:29](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:29)

```text
__device__ float3 operator-(float3 a, float3 b) {
  return make_float3(a.x - b.x, a.y - b.y, a.z - b.z);
}
```
<!-- context:end -->

## Connections
- [[float3]] - `references` [EXTRACTED]
- [[freeform_trial.cu]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_277