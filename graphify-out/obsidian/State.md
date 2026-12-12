---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 291"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_291
---

# State

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:132](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:132)

```text
// What is known about a point so far.
struct State {
  float best = kFar;  // a place this near is certain
  int count = 0;
  float lo[kPlaces];
  float hi[kPlaces];
  int side[kPlaces];
  bool open = false;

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
};
```
<!-- context:end -->

## Connections
- [[dot-add()_6]] - `method` [EXTRACTED]
- [[best]] - `defines` [EXTRACTED]
- [[count_11]] - `defines` [EXTRACTED]
- [[freeform_trial.cu]] - `contains` [EXTRACTED]
- [[hi_16]] - `defines` [EXTRACTED]
- [[lo_17]] - `defines` [EXTRACTED]
- [[look()_1]] - `references` [EXTRACTED]
- [[open_10]] - `defines` [EXTRACTED]
- [[side_15]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_291