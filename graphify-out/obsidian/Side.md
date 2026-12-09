---
source_file: "bench/freeform_trial.h"
type: "code"
community: "Community 245"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_245
---

# Side

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::trial::Side` · in [[freeform_trial.h]] · [bench/freeform_trial.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.h:45)

```cpp
// A straight bit of the boundary in the plane of the parameters, in millimetres.
struct Side {
  float a[2], b[2];
  float band;
  std::uint32_t before, after;
};
```
<!-- context:end -->

## Connections
- [[Part_1]] - `references` [EXTRACTED]
- [[a_3]] - `defines` [EXTRACTED]
- [[after_1]] - `defines` [EXTRACTED]
- [[b_3]] - `defines` [EXTRACTED]
- [[band_2]] - `defines` [EXTRACTED]
- [[before_1]] - `defines` [EXTRACTED]
- [[freeform_trial.h]] - `contains` [EXTRACTED]
- [[uint32_t_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_245