---
source_file: "include/fieldgeom/feature/check.h"
type: "code"
community: "Damage Records"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Damage_Records
---

# Coverage

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::Coverage` · in [[featurecheck.h]] · [include/fieldgeom/feature/check.h:78](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/check.h:78)

```cpp
// Every surface of the shape, once: each face of each leaf that is part of it. A face is either
// in a feature (named by it, or under one of its makers) or unrecognised. There is no third list.
struct Coverage {
  struct Face {
    graph::FaceOrigin face;
    graph::Owner owner;  // feature id 0 in `unrecognised`
  };
  std::vector<Face> in_features;
  std::vector<Face> unrecognised;
};
```
<!-- context:end -->

## Connections
- [[Face_1]] - `contains` [EXTRACTED]
- [[Report]] - `references` [EXTRACTED]
- [[featurecheck.h]] - `contains` [EXTRACTED]
- [[in_features]] - `defines` [EXTRACTED]
- [[unrecognised]] - `defines` [EXTRACTED]
- [[vector_65]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Damage_Records