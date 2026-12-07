---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L822"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# start_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:822](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:822)

```cpp
IVec3 start_of(const PieceCurve& c) {
  const Piece& piece = c.pieces.front();
  return divide(c.xyz[piece.first], c.w[piece.first]);
}
```
<!-- context:end -->

## Connections
- [[dot-end_point()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[TEST()]] - `calls` [INFERRED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[divide()]] - `calls` [EXTRACTED]
- [[nearest_on()_2]] - `calls` [EXTRACTED]
- [[stretch_box()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_6