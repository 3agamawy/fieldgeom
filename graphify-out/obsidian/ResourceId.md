---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 365"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_365
---

# ResourceId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::ResourceId` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:57)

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
- [[Node]] - `references` [EXTRACTED]
- [[Term]] - `references` [EXTRACTED]
- [[array_10]] - `references` [EXTRACTED]
- [[graph.h]] - `contains` [EXTRACTED]
- [[hash_1]] - `defines` [EXTRACTED]
- [[hex_of()]] - `references` [EXTRACTED]
- [[hex_to()]] - `references` [EXTRACTED]
- [[uint8_t_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_365