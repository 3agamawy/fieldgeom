---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 104"
location: "L270"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# plain()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:270](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:270)

```cpp
bool plain(const PEdge& e) { return e.pieces == kNoIndex && e.st.kind != CurveKind::Ellipse; }
```
<!-- context:end -->

## Connections
- [[dot-boundary()]] - `calls` [EXTRACTED]
- [[dot-edge_entry()]] - `calls` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[build_bricks()]] - `calls` [EXTRACTED]
- [[corners_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104