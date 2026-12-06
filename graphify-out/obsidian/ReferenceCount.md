---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Diagnostics Counts"
location: "L173"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# ReferenceCount

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::ReferenceCount` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:173](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:173)

```cpp
// Every reference the features hold (their inputs), counted by how it resolved.
struct ReferenceCount {
  std::uint64_t by_name = 0;
  std::uint64_t waiting = 0;
  std::uint64_t missing = 0;
  std::uint64_t not_found = 0;
  std::uint64_t total() const { return by_name + waiting + missing + not_found; }
};
```
<!-- context:end -->

## Connections
- [[dot-total()_1]] - `method` [EXTRACTED]
- [[Report]] - `references` [EXTRACTED]
- [[by_name]] - `defines` [EXTRACTED]
- [[count_references()]] - `references` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[missing_1]] - `defines` [EXTRACTED]
- [[not_found]] - `defines` [EXTRACTED]
- [[uint64_t_15]] - `references` [EXTRACTED]
- [[waiting_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts