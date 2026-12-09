---
source_file: "include/fieldgeom/api/simulate.h"
type: "code"
community: "Community 194"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_194
---

# MotionScore

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::MotionScore` · in [[apisimulate.h]] · [include/fieldgeom/api/simulate.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/simulate.h:51)

```cpp
struct MotionScore {
  // The least clearance of a whole motion is certain to be between at_least and clearance + bound,
  // the gaps of a file included. `clearance` is brick::kFar when no distance is known, and then
  // at_least is all there is. `pose` counts in Motions::poses.
  brep::brick::Score score;
  std::uint32_t what = 0;  // what the tool is nearest to: 0 the part, 1 the first one of `around`
  eval::PatchId patch;     // and which face of it
};
```
<!-- context:end -->

## Connections
- [[PatchId]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[SimulationResult]] - `references` [EXTRACTED]
- [[apisimulate.h]] - `contains` [EXTRACTED]
- [[patch_4]] - `defines` [EXTRACTED]
- [[score_1]] - `defines` [EXTRACTED]
- [[uint32_t_34]] - `references` [EXTRACTED]
- [[what_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_194