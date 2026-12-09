---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 335"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_335
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:140](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:140)

```text
  __device__ void add(float l, float h, int s) {
    if (l > best) {
      return;
    }
    if (count == kPlaces) {
      int kept = 0;
      for (int i = 0; i < count; ++i) {
        if (!(lo[i] > best)) {
          lo[kept] = lo[i];
          hi[kept] = hi[i];
          side[kept++] = side[i];
        }
      }
      count = kept;
      if (count == kPlaces) {  // join the new one to the last
        lo[count - 1] = fminf(lo[count - 1], l);
        hi[count - 1] = fminf(hi[count - 1], h);
        side[count - 1] = side[count - 1] == s ? s : 0;
        return;
      }
    }
    lo[count] = l;
    hi[count] = h;
    side[count++] = s;
  }
```
<!-- context:end -->

## Connections
- [[State]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_335