---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Web Stack Licences"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# FeatureId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::FeatureId` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:26](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:26)

```cpp
// Ids are given out once, in increasing order, and never reused, as for nodes.
struct FeatureId {
  std::uint64_t v = 0;
  friend constexpr auto operator<=>(const FeatureId&, const FeatureId&) = default;
};
```
<!-- context:end -->

## Connections
- [[FaceRef]] - `references` [EXTRACTED]
- [[Feature]] - `references` [EXTRACTED]
- [[Featuresfind()]] - `references` [EXTRACTED]
- [[Owner]] - `references` [EXTRACTED]
- [[Relation]] - `references` [EXTRACTED]
- [[RemoveFeature]] - `references` [EXTRACTED]
- [[Status]] - `references` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[feature_text()]] - `references` [EXTRACTED]
- [[uint64_t_13]] - `references` [EXTRACTED]
- [[v_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences