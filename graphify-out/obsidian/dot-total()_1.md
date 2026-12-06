---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Diagnostics Counts"
location: "L178"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# .total()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::ReferenceCount::total` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:178](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:178)

```cpp
  std::uint64_t total() const { return by_name + waiting + missing + not_found; }
```
<!-- context:end -->

## Connections
- [[ReferenceCount]] - `method` [EXTRACTED]
- [[uint64_t_15]] - `references` [EXTRACTED]
- [[write_text()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts