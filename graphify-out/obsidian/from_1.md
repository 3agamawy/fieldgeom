---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 138"
location: "L237"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_138
---

# from

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.h]] · [include/fieldgeom/api/engine.h:237](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:237)

```cpp
  // A cache of the scene `before`, which differs from this one by an edit. It is filled again
  // only where the two differ (view::dirty_boxes), and nothing else of it is touched. Null: the
  // cache is made from nothing.
  std::shared_ptr<const view::WitnessCache> from;
```
<!-- context:end -->

## Connections
- [[WitnessRequest]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_138