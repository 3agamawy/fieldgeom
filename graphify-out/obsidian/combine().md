---
source_file: "tests/oracle_test.cpp"
type: "code"
community: "Community 219"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# combine()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[oracle_test.cpp]] · [tests/oracle_test.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/tests/oracle_test.cpp:51)

```cpp
// A Boolean of the parts, in their order.
NodeId combine(Graph& g, Kind kind, const std::vector<NodeId>& parts) {
  return g.add(kind, std::span<const NodeId>(parts), std::span<const fg::graph::Scalar>());
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[Kind_11]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[oracle_test.cpp]] - `contains` [EXTRACTED]
- [[vector_49]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219