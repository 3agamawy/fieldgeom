---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 291"
location: "L82"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_291
---

# plain()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:82](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:82)

```cpp
bool plain(const PEdge& e) { return e.pieces == kNoIndex && e.st.kind != CurveKind::Ellipse; }
```
<!-- context:end -->

## Connections
- [[dot-edge()_3]] - `calls` [EXTRACTED]
- [[dot-edge_entries()]] - `calls` [EXTRACTED]
- [[dot-face()_3]] - `calls` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[corners_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_291