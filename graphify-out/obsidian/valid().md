---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 94"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_94
---

# valid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:45](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:45)

```cpp
bool valid(const Model& m, const CoEdge& ce) { return ce.edge < m.edges.size(); }
```
<!-- context:end -->

## Connections
- [[CoEdge]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[check()_2]] - `calls` [EXTRACTED]
- [[check_shell()]] - `calls` [EXTRACTED]
- [[planar_area()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_94