---
source_file: "include/fieldgeom/prim/formula_edges.h"
type: "code"
community: "Community 159"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# edge_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.h]] · [include/fieldgeom/prim/formula_edges.h:100](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula_edges.h:100)

```cpp
FG_HOT Edge edge_at(const Edge* edges, std::uint32_t i) {
#ifdef __CUDA_ARCH__
  Edge e;
  const float4* from = reinterpret_cast<const float4*>(edges + i);
  float4* to = reinterpret_cast<float4*>(&e);
  for (int k = 0; k < 6; ++k) {
    to[k] = __ldg(from + k);
  }
  return e;
#else
  return edges[i];
#endif
}
```
<!-- context:end -->

## Connections
- [[Edge]] - `references` [EXTRACTED]
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[close_look()]] - `calls` [INFERRED]
- [[formula_edges.h]] - `contains` [EXTRACTED]
- [[in_space()]] - `calls` [INFERRED]
- [[uint32_t_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159