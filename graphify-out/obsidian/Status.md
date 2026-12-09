---
source_file: "include/fieldgeom/feature/check.h"
type: "code"
community: "Community 90"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_90
---

# Status

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::Status` · in [[featurecheck.h]] · [include/fieldgeom/feature/check.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/check.h:55)

```cpp
struct Status {
  graph::FeatureId feature;
  State state = State::NotChecked;
  std::string what;    // what failed; empty when ok
  std::string where;   // on which node or face
  std::string remedy;  // what to do about it
  std::vector<FaceCheck> faces;
};
```
<!-- context:end -->

## Connections
- [[FaceCheck]] - `references` [EXTRACTED]
- [[FeatureId]] - `references` [EXTRACTED]
- [[State_2]] - `references` [EXTRACTED]
- [[faces_17]] - `defines` [EXTRACTED]
- [[feature_6]] - `defines` [EXTRACTED]
- [[featurecheck.h]] - `contains` [EXTRACTED]
- [[remedy]] - `defines` [EXTRACTED]
- [[state_10]] - `defines` [EXTRACTED]
- [[string_109]] - `references` [EXTRACTED]
- [[vector_120]] - `references` [EXTRACTED]
- [[what_3]] - `defines` [EXTRACTED]
- [[where_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_90