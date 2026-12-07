---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L663"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .end_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:663](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:663)

```cpp
  Vec3 end_point(const PEdge& e, int end) const {
    if (e.pieces != kNoIndex) {
      const PieceCurve& c = d_.curves[e.pieces];
      return (end == 0 ? start_of(c) : end_of(c)).mid();
    }
    return (end == 0 ? start_of(e.st) : end_of(e.st)).mid();
  }
```
<!-- context:end -->

## Connections
- [[dot-boundary()]] - `calls` [EXTRACTED]
- [[dot-edge_entry()]] - `calls` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[end_of()_1]] - `calls` [INFERRED]
- [[start_of()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_89