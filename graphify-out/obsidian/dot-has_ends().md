---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L660"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .has_ends()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:660](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:660)

```cpp
  static bool has_ends(const PEdge& e) {
    return e.pieces != kNoIndex || e.st.kind == CurveKind::Line || e.st.sweep != Sweep::Full;
  }
```
<!-- context:end -->

## Connections
- [[dot-boundary()]] - `calls` [EXTRACTED]
- [[dot-edge_entry()]] - `calls` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89