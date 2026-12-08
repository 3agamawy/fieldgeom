---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L363"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# turn_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:363](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:363)

```cpp
FG_HD void turn_of(const Pose& pose, double* turn) {
  const double w = static_cast<double>(pose.turn[0]);
  const double x = static_cast<double>(pose.turn[1]);
  const double y = static_cast<double>(pose.turn[2]);
  const double z = static_cast<double>(pose.turn[3]);
  const double s = 2.0 / (w * w + x * x + y * y + z * z);
  turn[0] = 1.0 - s * (y * y + z * z);
  turn[1] = s * (x * y - w * z);
  turn[2] = s * (x * z + w * y);
  turn[3] = s * (x * y + w * z);
  turn[4] = 1.0 - s * (x * x + z * z);
  turn[5] = s * (y * z - w * x);
  turn[6] = s * (x * z - w * y);
  turn[7] = s * (y * z + w * x);
  turn[8] = 1.0 - s * (x * x + y * y);
}
```
<!-- context:end -->

## Connections
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[look_closer()]] - `calls` [EXTRACTED]
- [[score_pose()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111