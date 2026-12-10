---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 162"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:45](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:45)

```text
__device__ Spot evaluate(const float3 (&c)[4][4], float s, float t) {
  float3 a[4];  // the coefficients of s^i, and their first two derivatives in t
  float3 b[4];
  float3 d[4];
  for (int i = 0; i < 4; ++i) {
    a[i] = c[i][0] + t * (c[i][1] + t * (c[i][2] + t * c[i][3]));
    b[i] = c[i][1] + t * (2.0F * c[i][2] + (3.0F * t) * c[i][3]);
    d[i] = 2.0F * c[i][2] + (6.0F * t) * c[i][3];
  }
  Spot o;
  o.at = a[0] + s * (a[1] + s * (a[2] + s * a[3]));
  o.u = a[1] + s * (2.0F * a[2] + (3.0F * s) * a[3]);
  o.uu = 2.0F * a[2] + (6.0F * s) * a[3];
  o.v = b[0] + s * (b[1] + s * (b[2] + s * b[3]));
  o.uv = b[1] + s * (2.0F * b[2] + (3.0F * s) * b[3]);
  o.vv = d[0] + s * (d[1] + s * (d[2] + s * d[3]));
  return o;
}
```
<!-- context:end -->

## Connections
- [[float3]] - `references` [EXTRACTED]
- [[freeform_trial.cu]] - `contains` [EXTRACTED]
- [[look()_1]] - `calls` [EXTRACTED]
- [[near_points()]] - `calls` [INFERRED]
- [[run()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_162