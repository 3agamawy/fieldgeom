---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 94"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_94
---

# Datum

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Datum` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:93](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:93)

```cpp
struct Datum {
  DatumId id;
  std::string name;
  DatumKind kind = DatumKind::Point;
  std::vector<Scalar> args;
  friend bool operator==(const Datum&, const Datum&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-datum()]] - `references` [EXTRACTED]
- [[AddDatum]] - `references` [EXTRACTED]
- [[DatumId]] - `references` [EXTRACTED]
- [[DatumKind]] - `references` [EXTRACTED]
- [[Features]] - `references` [EXTRACTED]
- [[Featuresfind_datum()]] - `references` [EXTRACTED]
- [[Scalar]] - `references` [EXTRACTED]
- [[args_2]] - `defines` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[id_17]] - `defines` [EXTRACTED]
- [[kind_18]] - `defines` [EXTRACTED]
- [[name_25]] - `defines` [EXTRACTED]
- [[string_60]] - `references` [EXTRACTED]
- [[vector_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_94