---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L463"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# Undo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:463](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:463)

```cpp
// Puts everything back as it was before a stretch was started.
struct Undo {
  PieceCurve& out;
  std::size_t points;
  std::size_t pieces;
  Box3 box;
  explicit Undo(PieceCurve& o)
      : out(o), points(o.xyz.size()), pieces(o.pieces.size()), box(o.box) {}
  const char* operator()(const char* why) const {
    out.xyz.resize(points);
    out.w.resize(points);
    out.pieces.resize(pieces);
    out.box = box;
    return why;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-Undo()_2]] - `method` [EXTRACTED]
- [[dot-operator()()_6]] - `method` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[box_18]] - `defines` [EXTRACTED]
- [[pieces_12]] - `defines` [EXTRACTED]
- [[points_32]] - `defines` [EXTRACTED]
- [[size_t_61]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6