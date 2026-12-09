---
source_file: "src/brep/patch_pieces.h"
type: "code"
community: "Community 260"
location: "L19"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_260
---

# box

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_pieces.h]] · [src/brep/patch_pieces.h:19](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.h:19)

```cpp
  std::uint32_t tree = 0;  // as PieceNode::child
  double error = 0.0;      // the face is within this of its pieces, float32 included
  Box3 box;
```
<!-- context:end -->

## Connections
- [[PartOfFace]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_260