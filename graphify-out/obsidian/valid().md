---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 99"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_99
---

# valid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.cpp]] · [src/brep/check.cpp:45](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:45)

```cpp
bool valid(const Model& m, const CoEdge& ce) { return ce.edge < m.edges.size(); }
```
<!-- context:end -->

## Connections
- [[CoEdge]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[check()_1]] - `calls` [EXTRACTED]
- [[check.cpp]] - `contains` [EXTRACTED]
- [[check_shell()]] - `calls` [EXTRACTED]
- [[planar_area()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_99