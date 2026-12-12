---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 246"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# End

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::End` · in [[witness.h]] · [include/fieldgeom/view/witness.h:49](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:49)

```cpp
// Where the piece of a witness ends: a straight line in the plane of its disc.
struct End {
  Vec3 along;       // of unit length, at a right angle to the normal, from the point to the line
  double at = 0.0;  // the line is dot(x - point, along) = at, mm. Above 0, under the footprint
  friend bool operator==(const End&, const End&) = default;
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[Witness]] - `references` [EXTRACTED]
- [[along_1]] - `defines` [EXTRACTED]
- [[at_17]] - `defines` [EXTRACTED]
- [[choose()_1]] - `references` [EXTRACTED]
- [[end_of()]] - `references` [EXTRACTED]
- [[witness.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246