---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L827"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# end_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:827](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:827)

```cpp
IVec3 end_of(const PieceCurve& c) {
  const Piece& piece = c.pieces.back();
  return divide(c.xyz[piece.first + piece.degree], c.w[piece.first + piece.degree]);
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