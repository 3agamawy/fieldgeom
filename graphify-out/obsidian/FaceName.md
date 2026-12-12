---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 45"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_45
---

# FaceName

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::FaceName` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:48)

```cpp
// A face name, stored as data: the feature it belongs to holds it, the role says what the face
// is to the feature ("wall", "floor"), the number tells faces of one role apart (from 1), and
// the origin is where the face comes from now. When a feature is rebuilt its names are kept and
// their origins change, so whatever refers to "the wall of H1" still finds it.
struct FaceName {
  std::string role;
  std::uint32_t number = 1;
  FaceOrigin origin;
  friend bool operator==(const FaceName&, const FaceName&) = default;
};
```
<!-- context:end -->

## Connections
- [[FaceCheck]] - `references` [EXTRACTED]
- [[FaceOrigin]] - `references` [EXTRACTED]
- [[Feature]] - `references` [EXTRACTED]
- [[face_text()]] - `references` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[number_1]] - `defines` [EXTRACTED]
- [[origin_5]] - `defines` [EXTRACTED]
- [[role_6]] - `defines` [EXTRACTED]
- [[string_115]] - `references` [EXTRACTED]
- [[uint32_t_92]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_45