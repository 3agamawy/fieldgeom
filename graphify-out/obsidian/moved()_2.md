---
source_file: "tests/brep_support.h"
type: "code"
community: "Diagnostics Counts"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# moved()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:65](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:65)

```cpp
inline NodeId moved(Graph& g, NodeId n, Vec3 by) {
  return g.add(Kind::Transform, {n}, {by.x, by.y, by.z});
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[TEST()_11]] - `calls` [INFERRED]
- [[TEST()_26]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[box_between()]] - `calls` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[part_twin()]] - `calls` [INFERRED]
- [[twin_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts