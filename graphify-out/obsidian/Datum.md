---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Web Stack Licences"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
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
- [[args_1]] - `defines` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[id_15]] - `defines` [EXTRACTED]
- [[kind_16]] - `defines` [EXTRACTED]
- [[name_21]] - `defines` [EXTRACTED]
- [[string_57]] - `references` [EXTRACTED]
- [[vector_62]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences