---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 279"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# Side

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:110](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:110)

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
- [[Piece_3]] - `references` [EXTRACTED]
- [[carrier_1]] - `defines` [EXTRACTED]
- [[face_19]] - `defines` [EXTRACTED]
- [[shows]] - `defines` [EXTRACTED]
- [[sign]] - `defines` [EXTRACTED]
- [[table.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_63]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279