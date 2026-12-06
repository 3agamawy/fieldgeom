---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Diagnostics Counts"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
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
- [[id_11]] - `defines` [EXTRACTED]
- [[kind_12]] - `defines` [EXTRACTED]
- [[name_18]] - `defines` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]
- [[vector_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts