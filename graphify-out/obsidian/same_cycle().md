---
source_file: "tests/reader_test.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L182"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# same_cycle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:182](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:182)

```cpp
// A loop may start at any of its edges: the same cycle, compared up to rotation.
bool same_cycle(const fg::brep::Model& m, const fg::brep::Loop& loop, const XLoop& want) {
  const std::size_t n = want.coedges.size();
  if (loop.coedges.size() != n) return false;
  if (n == 0) return true;
  for (std::size_t shift = 0; shift < n; ++shift) {
    bool same = true;
    for (std::size_t c = 0; c < n && same; ++c) {
      const fg::brep::CoEdge& ce = loop.coedges[(c + shift) % n];
      same = ce.edge < m.edges.size() &&
             m.edges[ce.edge].source.entity_id == want.coedges[c].edge &&
             ce.reversed == want.coedges[c].reversed;
    }
    if (same) return true;
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[Loop]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[XLoop]] - `references` [EXTRACTED]
- [[expect_part()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types