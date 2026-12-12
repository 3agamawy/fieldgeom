---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 138"
location: "L232"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_138
---

# WitnessRequest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::WitnessRequest` · in [[engine.h]] · [include/fieldgeom/api/engine.h:232](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:232)

```cpp
// Plan B: the cache of points on the surface.
struct WitnessRequest {
  view::WitnessOptions options;
  // A cache of the scene `before`, which differs from this one by an edit. It is filled again
  // only where the two differ (view::dirty_boxes), and nothing else of it is touched. Null: the
  // cache is made from nothing.
  std::shared_ptr<const view::WitnessCache> from;
  std::shared_ptr<const Scene> before;
};
```
<!-- context:end -->

## Connections
- [[Enginewitnesses()]] - `references` [EXTRACTED]
- [[Scene_5]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[WitnessJobImpl]] - `references` [EXTRACTED]
- [[WitnessOptions]] - `references` [EXTRACTED]
- [[before]] - `defines` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[from_1]] - `defines` [EXTRACTED]
- [[options_1]] - `defines` [EXTRACTED]
- [[shared_ptr_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_138