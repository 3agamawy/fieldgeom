---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 18"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_18
---

# ResourceId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::ResourceId` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:59)

```cpp
// The content hash of a blob kept outside the graph, such as an imported solid.
struct ResourceId {
  std::array<std::uint8_t, 32> hash{};
  friend constexpr auto operator<=>(const ResourceId&, const ResourceId&) = default;
};
```
<!-- context:end -->

## Connections
- [[Graphadd_face_set()]] - `references` [EXTRACTED]
- [[Graphadd_sweep()]] - `references` [EXTRACTED]
- [[Node]] - `references` [EXTRACTED]
- [[Term]] - `references` [EXTRACTED]
- [[array_7]] - `references` [EXTRACTED]
- [[graph.h]] - `contains` [EXTRACTED]
- [[hash_1]] - `defines` [EXTRACTED]
- [[hex_of()]] - `references` [EXTRACTED]
- [[hex_to()]] - `references` [EXTRACTED]
- [[uint8_t_7]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_18