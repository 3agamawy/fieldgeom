---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 258"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# Side

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:51)

```cpp
// A piece of the design is inside where, for one of its groups, every surface has the point on
// its inner side: sign * value < 0.
struct Side {
  std::uint32_t carrier = 0;
  double sign = 1.0;
  std::uint32_t face = 0;  // the face of the piece that lies on the surface
  bool shows = true;       // false: the cut between the parts of a capsule, which is no face
};
```
<!-- context:end -->

## Connections
- [[dot-on_face()]] - `references` [EXTRACTED]
- [[dot-side()]] - `references` [EXTRACTED]
- [[Piece_1]] - `references` [EXTRACTED]
- [[carrier_3]] - `defines` [EXTRACTED]
- [[face_18]] - `defines` [EXTRACTED]
- [[shows_1]] - `defines` [EXTRACTED]
- [[sign]] - `defines` [EXTRACTED]
- [[table.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_258