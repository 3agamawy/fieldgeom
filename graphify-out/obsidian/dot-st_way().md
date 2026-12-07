---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L735"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .st_way()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:735](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:735)

```cpp
  // From an end of a line edge along the edge.
  static Vec3 st_way(const PEdge& e, int end) { return end == 0 ? e.st.frame.x : -e.st.frame.x; }
```
<!-- context:end -->

## Connections
- [[dot-edge_entry()]] - `calls` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89