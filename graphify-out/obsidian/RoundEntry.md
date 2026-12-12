---
source_file: "include/fieldgeom/api/document.h"
type: "code"
community: "Community 406"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_406
---

# RoundEntry

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::RoundEntry` · in [[document.h]] · [include/fieldgeom/api/document.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/document.h:45)

```cpp
// One round feature of an imported solid, as it was recognised and as it is now.
struct RoundEntry {
  std::uint32_t solid = 0;  // index into Scene::solids
  std::uint32_t index = 0;  // its number among that solid's features
  feature::RoundFeature feature;
  feature::RoundStatus status;  // ok when it was never edited
  bool edited = false;
  bool removed = false;
  double radius = 0.0;  // now
  Vec3 shift;           // now
};
```
<!-- context:end -->

## Connections
- [[RoundFeature]] - `references` [EXTRACTED]
- [[RoundStatus]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[document.h]] - `contains` [EXTRACTED]
- [[edited]] - `defines` [EXTRACTED]
- [[feature_5]] - `defines` [EXTRACTED]
- [[index_1]] - `defines` [EXTRACTED]
- [[radius_10]] - `defines` [EXTRACTED]
- [[removed_1]] - `defines` [EXTRACTED]
- [[shift_1]] - `defines` [EXTRACTED]
- [[solid_11]] - `defines` [EXTRACTED]
- [[status_16]] - `defines` [EXTRACTED]
- [[uint32_t_85]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_406