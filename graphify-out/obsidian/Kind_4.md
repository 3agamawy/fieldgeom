---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 339"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_339
---

# Kind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::Element::Kind` · in [[elements.h]] · [src/mesh/elements.h:20](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h:20)

```cpp
  enum class Kind : std::uint8_t {
    Plane,    // v = the plane's four numbers, with its distance moved by the offset
    BoxPart,  // a face of a box, or a rounded edge or corner of one that was grown
    Segment,  // turned about z: the line from (v0, v1) to (v2, v3) with the normal (v4, v5)
    Arc,      // turned about z: the circle about (v0, v1) with the radius v2
    Blob      // an imported solid, whose faces are not listed here
  };
```
<!-- context:end -->

## Connections
- [[Arc_3]] - `case_of` [EXTRACTED]
- [[Blob]] - `case_of` [EXTRACTED]
- [[BoxPart]] - `case_of` [EXTRACTED]
- [[Element]] - `defines` [EXTRACTED]
- [[Plane_4]] - `case_of` [EXTRACTED]
- [[Segment]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_339