---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 88"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# FaceRef

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::FaceRef` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:56)

```cpp
// A reference to a named face of a feature. Number 0 means every face of that role.
struct FaceRef {
  FeatureId feature;
  std::string role;
  std::uint32_t number = 1;
  friend bool operator==(const FaceRef&, const FaceRef&) = default;
};
```
<!-- context:end -->

## Connections
- [[Feature]] - `references` [EXTRACTED]
- [[FeatureId]] - `references` [EXTRACTED]
- [[feature_4]] - `defines` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[number_3]] - `defines` [EXTRACTED]
- [[resolve()]] - `references` [EXTRACTED]
- [[role_6]] - `defines` [EXTRACTED]
- [[string_57]] - `references` [EXTRACTED]
- [[uint32_t_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88