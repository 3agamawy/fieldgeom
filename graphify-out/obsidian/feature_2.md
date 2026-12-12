---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 141"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# feature

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.h]] · [include/fieldgeom/feature/edit.h:60](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:60)

```cpp
  RoundFeature imported;           // the feature as it was recognised
  std::vector<RoundFeature> with;  // a hole: the countersinks that go with it
  graph::FeatureId feature;        // the record of the edit among the shape's features
```
<!-- context:end -->

## Connections
- [[EditedRound]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141