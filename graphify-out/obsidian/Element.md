---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 103"
location: "L19"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_103
---

# Element

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::Element` · in [[elements.h]] · [src/mesh/elements.h:19](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h:19)

```cpp
struct Element {
  enum class Kind : std::uint8_t {
    Plane,    // v = the plane's four numbers, with its distance moved by the offset
    BoxPart,  // a face of a box, or a rounded edge or corner of one that was grown
    Segment,  // turned about z: the line from (v0, v1) to (v2, v3) with the normal (v4, v5)
    Arc,      // turned about z: the circle about (v0, v1) with the radius v2
    Blob      // an imported solid, whose faces are not listed here
  };
  Kind kind = Kind::Blob;
  // BoxPart: -1, 0 or +1 per axis, the axes the part faces. Arc: which side of its centre it
  // keeps to, away from the axis and along it (0: both).
  signed char side[3] = {0, 0, 0};
  bool flipped = false;     // the material is on the other side: the leaf is cut away
  std::uint32_t place = 0;  // the leaf's placement, an index into Elements::places
  double v[6] = {};
};
```
<!-- context:end -->

## Connections
- [[Elements]] - `references` [EXTRACTED]
- [[Kind_5]] - `defines` [EXTRACTED]
- [[elements.h]] - `contains` [EXTRACTED]
- [[flipped]] - `defines` [EXTRACTED]
- [[place_4]] - `defines` [EXTRACTED]
- [[side_5]] - `defines` [EXTRACTED]
- [[uint32_t_1]] - `references` [EXTRACTED]
- [[v_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_103