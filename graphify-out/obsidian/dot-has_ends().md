---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L350"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# .has_ends()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:350](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:350)

```cpp
  static bool has_ends(const PEdge& e) {
    return e.pieces != kNoIndex || e.st.kind == CurveKind::Line || e.st.sweep != Sweep::Full;
  }
```
<!-- context:end -->

## Connections
- [[dot-edge_entries()]] - `calls` [EXTRACTED]
- [[dot-face()_3]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217