---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# TrimSide

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::TrimSide` · in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:42](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:42)

```cpp
// The boundary of a face in the plane of its parameters, which are written in millimetres from the
// middle of the face: straight bits, the face on their left, and boxes around them.
struct TrimSide {
  float a[2], b[2];
  float band;  // the true boundary is within this of it
  std::uint32_t before, after;
};
```
<!-- context:end -->

## Connections
- [[Engine]] - `references` [EXTRACTED]
- [[Patches]] - `references` [EXTRACTED]
- [[Pieces]] - `references` [EXTRACTED]
- [[Tables]] - `references` [EXTRACTED]
- [[a_14]] - `defines` [EXTRACTED]
- [[after_1]] - `defines` [EXTRACTED]
- [[b_13]] - `defines` [EXTRACTED]
- [[band_3]] - `defines` [EXTRACTED]
- [[before_3]] - `defines` [EXTRACTED]
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[uint32_t_103]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60