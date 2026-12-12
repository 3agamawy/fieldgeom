---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L356"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .end_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:356](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:356)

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
- [[dot-edge_entries()]] - `calls` [EXTRACTED]
- [[dot-face()_3]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[end_of()_2]] - `calls` [INFERRED]
- [[start_of()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_157