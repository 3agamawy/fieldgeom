---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 45"
location: "L150"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_45
---

# Owner

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Owner` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:150](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:150)

```cpp
// The feature a surface belongs to, and under which name. First a feature that names the face,
// then one that owns the node or a node above it. Null feature id: none.
struct Owner {
  FeatureId feature;
  std::string role;  // empty: the face is under a maker of the feature but has no name
  std::uint32_t number = 0;
};
```
<!-- context:end -->

## Connections
- [[Face_2]] - `references` [EXTRACTED]
- [[FeatureId]] - `references` [EXTRACTED]
- [[Named]] - `references` [EXTRACTED]
- [[feature_8]] - `defines` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[number_3]] - `defines` [EXTRACTED]
- [[owner_of()]] - `references` [EXTRACTED]
- [[role_8]] - `defines` [EXTRACTED]
- [[string_115]] - `references` [EXTRACTED]
- [[uint32_t_92]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_45