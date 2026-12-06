---
source_file: "tests/scene_support.h"
type: "code"
community: "View Page Builder"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# placed_primitives()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:124](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:124)

```cpp
inline std::vector<Placed> placed_primitives(const Graph& g, NodeId root) {
  std::vector<Placed> out;
  collect(g, root, Frame3{}, 1.0, out);
  return out;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Placed_1]] - `references` [EXTRACTED]
- [[collect()]] - `calls` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]
- [[surface_cloud()]] - `calls` [EXTRACTED]
- [[vector_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder