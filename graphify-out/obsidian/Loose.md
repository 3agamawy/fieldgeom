---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 91"
location: "L173"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_91
---

# Loose

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::Data::Loose` · in [[face_set_data.h]] · [src/brep/face_set_data.h:173](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:173)

```cpp
  // The faces with a gap, largest first (docs/specs/P2.md, section 14). Decisions still use
  // `slack`; a stated bound adds only the gaps of the faces that could be the nearest.
  struct Loose {
    double gap;          // in mm, at most info.tolerance
    Box3 box;            // holds the face, or everything when it has no box
    std::uint32_t face;  // index into `faces`
  };
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[FaceSetData]] - `defines` [EXTRACTED]
- [[box_22]] - `defines` [EXTRACTED]
- [[face_44]] - `defines` [EXTRACTED]
- [[gap_1]] - `defines` [EXTRACTED]
- [[uint32_t_110]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_91