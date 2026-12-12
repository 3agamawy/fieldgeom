---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 402"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_402
---

# Creases

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::Creases` · in [[export.h]] · [include/fieldgeom/mesh/export.h:128](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:128)

```cpp
struct Creases {
  std::vector<CreasePoint> points;
  std::vector<Crease> edges;  // sorted by the records' bits
  std::uint64_t asked = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-creases()]] - `references` [EXTRACTED]
- [[Crease]] - `references` [EXTRACTED]
- [[CreasePoint]] - `references` [EXTRACTED]
- [[asked_12]] - `defines` [EXTRACTED]
- [[corners()]] - `references` [EXTRACTED]
- [[edges_7]] - `defines` [EXTRACTED]
- [[export.h]] - `contains` [EXTRACTED]
- [[points_24]] - `defines` [EXTRACTED]
- [[uint64_t_55]] - `references` [EXTRACTED]
- [[vector_129]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_402