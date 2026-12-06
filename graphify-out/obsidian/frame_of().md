---
source_file: "tests/scene_support.h"
type: "code"
community: "View Page Builder"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# frame_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:55)

```cpp
// The frame a Transform node places its input in.
inline Frame3 frame_of(const Graph& g, const Node& n) {
  double v[12] = {0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1};
  for (std::size_t i = 0; i < n.args.size(); ++i) {
    v[i] = g.value(n.args[i]);
  }
  return {{v[0], v[1], v[2]}, {v[3], v[4], v[5]}, {v[6], v[7], v[8]}, {v[9], v[10], v[11]}};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[Node_8]] - `references` [EXTRACTED]
- [[collect()]] - `calls` [EXTRACTED]
- [[plain_field()]] - `calls` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder