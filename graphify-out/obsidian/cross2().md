---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 286"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_286
---

# cross2()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:66](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:66)

```text
__device__ float cross2(const float* a, const float* b, const float* p) {
  return (b[0] - a[0]) * (p[1] - a[1]) - (b[1] - a[1]) * (p[0] - a[0]);
}
```
<!-- context:end -->

## Connections
- [[freeform_trial.cu]] - `contains` [EXTRACTED]
- [[inside()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_286