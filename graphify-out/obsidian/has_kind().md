---
source_file: "tests/scene_support.h"
type: "code"
community: "View Page Builder"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# has_kind()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:140](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:140)

```cpp
inline bool has_kind(const Graph& g, NodeId id, Kind kind) {
  const Node& n = *g.find(id);
  if (n.kind == kind) {
    return true;
  }
  for (const NodeId child : g.active_inputs(n)) {
    if (has_kind(g, child, kind)) {
      return true;
    }
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[Kind_10]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[has_kind()]] - `calls` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]
- [[surface_cloud()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder