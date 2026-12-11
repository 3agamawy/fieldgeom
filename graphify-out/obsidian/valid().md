---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 117"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_117
---

# valid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:49)

```cpp
bool valid(const Model& m, const CoEdge& ce) { return ce.edge < m.edges.size(); }
```
<!-- context:end -->

## Connections
- [[CoEdge]] - `references` [EXTRACTED]
- [[Model_4]] - `references` [EXTRACTED]
- [[any_same_way()]] - `calls` [EXTRACTED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[check()]] - `calls` [EXTRACTED]
- [[check_shell()]] - `calls` [EXTRACTED]
- [[join_vertices()]] - `calls` [EXTRACTED]
- [[planar_area()]] - `calls` [EXTRACTED]
- [[turn_loops()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_117