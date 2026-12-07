---
source_file: "include/fieldgeom/brep/bezier.h"
type: "code"
community: "Community 6"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# Crossing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Crossing` · in [[bezier.h]] · [include/fieldgeom/brep/bezier.h:76](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bezier.h:76)

```cpp
struct Crossing {
  IVec3 at;  // contains the place
  // Exactly one crossing lies there, strictly inside a piece, and the curve passes through the
  // plane. Otherwise the place may hold any number of crossings, or none.
  bool certain = false;
  std::uint32_t piece = 0;  // the piece it was found on
};
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[at_3]] - `defines` [EXTRACTED]
- [[bezier.h]] - `contains` [EXTRACTED]
- [[certain]] - `defines` [EXTRACTED]
- [[crossings()]] - `references` [EXTRACTED]
- [[piece_1]] - `defines` [EXTRACTED]
- [[uint32_t_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6