---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 40"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# DatumId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::DatumId` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:30)

```cpp
struct DatumId {
  std::uint64_t v = 0;
  friend constexpr auto operator<=>(const DatumId&, const DatumId&) = default;
};
```
<!-- context:end -->

## Connections
- [[Datum]] - `references` [EXTRACTED]
- [[Featuresfind_datum()]] - `references` [EXTRACTED]
- [[RemoveDatum]] - `references` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[uint64_t_37]] - `references` [EXTRACTED]
- [[v_12]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40