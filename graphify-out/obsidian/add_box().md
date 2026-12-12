---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L354"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# add_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:354](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:354)

```cpp
void add_box(PieceCurve& out, Piece& piece) {
  IVec3 all;
  for (std::uint32_t j = 0; j <= piece.degree; ++j) {
    const IVec3 point = divide(out.xyz[piece.first + j], out.w[piece.first + j]);
    all = j == 0 ? point : hull(all, point);
  }
  piece.box = all.box();
  out.box = out.pieces.empty() ? piece.box : hull(out.box, piece.box);
}
```
<!-- context:end -->

## Connections
- [[dot-box()_3]] - `calls` [INFERRED]
- [[Piece_14]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[add_conic()]] - `calls` [EXTRACTED]
- [[append()]] - `calls` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[divide()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6