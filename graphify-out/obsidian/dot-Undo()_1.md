---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L468"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# .Undo()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:468](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:468)

```cpp
  explicit Undo(PieceCurve& o)
      : out(o), points(o.xyz.size()), pieces(o.pieces.size()), box(o.box) {}
```
<!-- context:end -->

## Connections
- [[PieceCurve]] - `references` [EXTRACTED]
- [[Undo]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6