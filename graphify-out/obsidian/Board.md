---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 104"
location: "L250"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# Board

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Board` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:250](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:250)

```text
// The scores of all runs while they are being worked out.
struct Board {
  unsigned long long* best;  // key() of the nearest pose of each run
  unsigned* low;             // Score::at_least, as ordered()
  unsigned* gouging;
  unsigned* unsure;
  Score* nearest;  // what the nearest pose says
  Open* open;
  unsigned* open_count;
  unsigned open_room;
};
```
<!-- context:end -->

## Connections
- [[Open]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[best]] - `defines` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[gouging_1]] - `defines` [EXTRACTED]
- [[keep_nearest()]] - `references` [EXTRACTED]
- [[low]] - `defines` [EXTRACTED]
- [[nearest_2]] - `defines` [EXTRACTED]
- [[open_1]] - `defines` [EXTRACTED]
- [[open_count]] - `defines` [EXTRACTED]
- [[open_room]] - `defines` [EXTRACTED]
- [[score_poses()]] - `references` [EXTRACTED]
- [[unsure_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104