---
source_file: "bench/freeform_trial.h"
type: "code"
community: "Community 331"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_331
---

# Answer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::trial::Answer` · in [[freeform_trial.h]] · [bench/freeform_trial.h:65](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.h:65)

```cpp
struct Answer {
  float lo, hi;         // the distance to the faces, their edges included
  std::int8_t side;     // +1: on the side the surface's normal points to. 0: not certain
  std::uint8_t open;    // handed back: no answer
  std::uint16_t looks;  // pieces looked at
};
```
<!-- context:end -->

## Connections
- [[freeform_trial.h]] - `contains` [EXTRACTED]
- [[hi_19]] - `defines` [EXTRACTED]
- [[int8_t]] - `references` [EXTRACTED]
- [[lo_20]] - `defines` [EXTRACTED]
- [[looks_1]] - `defines` [EXTRACTED]
- [[open_11]] - `defines` [EXTRACTED]
- [[side_17]] - `defines` [EXTRACTED]
- [[uint16_t_2]] - `references` [EXTRACTED]
- [[uint8_t_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_331