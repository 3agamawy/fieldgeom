---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 80"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_80
---

# Resolved

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Resolved` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:166](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:166)

```cpp
struct Resolved {
  Found how = Found::NotFound;
  std::vector<FaceOrigin> faces;  // empty unless ByName or Waiting
};
```
<!-- context:end -->

## Connections
- [[FaceOrigin]] - `references` [EXTRACTED]
- [[Found_2]] - `references` [EXTRACTED]
- [[faces_15]] - `defines` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[how]] - `defines` [EXTRACTED]
- [[resolve()]] - `references` [EXTRACTED]
- [[vector_115]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_80