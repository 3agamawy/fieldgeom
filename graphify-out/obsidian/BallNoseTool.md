---
source_file: "include/fieldgeom/api/simulate.h"
type: "code"
community: "Community 443"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_443
---

# BallNoseTool

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::BallNoseTool` · in [[apisimulate.h]] · [include/fieldgeom/api/simulate.h:81](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/simulate.h:81)

```cpp
// A tool that turns about its z axis, as balls. The tip is at 0.
struct BallNoseTool {
  double radius = 3.0;
  double length = 45.0;  // from the tip to the holder
  double holder_radius = 12.0;
  double holder_length = 60.0;
  double miss = 0.1;         // how far the shank may stick out of its balls
  double holder_miss = 1.0;  // the holder is taken up to about 1.5 times this too large
};
```
<!-- context:end -->

## Connections
- [[apisimulate.h]] - `contains` [EXTRACTED]
- [[balls()]] - `references` [EXTRACTED]
- [[holder_length]] - `defines` [EXTRACTED]
- [[holder_miss]] - `defines` [EXTRACTED]
- [[holder_radius]] - `defines` [EXTRACTED]
- [[length_1]] - `defines` [EXTRACTED]
- [[miss_2]] - `defines` [EXTRACTED]
- [[radius_14]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_443