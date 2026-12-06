---
source_file: "tests/scene_support.h"
type: "code"
community: "View Page Builder"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# kernel_sizes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:47)

```cpp
// A primitive node's sizes as the kernel wants them: radii and half sizes.
inline Params kernel_sizes(const Graph& g, const Node& n) {
  Params k{};
  for (std::size_t i = 0; i < n.args.size(); ++i) {
    k[i] = (n.kind == Kind::Plane ? 1.0 : 0.5) * g.value(n.args[i]);
  }
  return k;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[Node_8]] - `references` [EXTRACTED]
- [[Params_1]] - `references` [EXTRACTED]
- [[collect()]] - `calls` [EXTRACTED]
- [[plain_field()]] - `calls` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder