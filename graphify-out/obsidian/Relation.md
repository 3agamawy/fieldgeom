---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 240"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# Relation

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Relation` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:65](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:65)

```cpp
struct Relation {
  RelationKind kind = RelationKind::DependsOn;
  FeatureId to;
  friend bool operator==(const Relation&, const Relation&) = default;
};
```
<!-- context:end -->

## Connections
- [[Feature]] - `references` [EXTRACTED]
- [[FeatureId]] - `references` [EXTRACTED]
- [[RelationKind]] - `references` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[kind_14]] - `defines` [EXTRACTED]
- [[to_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240