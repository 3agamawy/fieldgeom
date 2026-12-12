---
source_file: "bench/freeform_trial.h"
type: "code"
community: "Community 92"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_92
---

# Query

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::trial::Query` · in [[freeform_trial.h]] · [bench/freeform_trial.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.h:75)

```cpp
// A point, and how far the nearest edge of a freeform face is. Both sides of the trial are given
// that: the engine finds it elsewhere, and only places inside the faces are looked for here.
struct Query {
  Vec3 at;
  double edge = 0.0;
};
```
<!-- context:end -->

## Connections
- [[TEST()_48]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at_40]] - `defines` [EXTRACTED]
- [[edge_22]] - `defines` [EXTRACTED]
- [[freeform_trial.h]] - `contains` [EXTRACTED]
- [[measure()_1]] - `references` [EXTRACTED]
- [[nearest()_3]] - `references` [EXTRACTED]
- [[search()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_92