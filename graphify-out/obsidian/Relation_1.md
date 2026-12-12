---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 440"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_440
---

# Relation

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::dfm::Relation` · in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:36](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:36)

```cpp
// --------------------------------------------------------------------------------- clearance
enum class Relation : std::uint8_t {
  Unknown,   // the fields gave no certified distance: nothing is known
  Apart,     // the least distance is certainly above 0
  Touching,  // 0 is not excluded: they touch, or they are closer than `most`
  Cutting    // a point is certainly inside both
};
```
<!-- context:end -->

## Connections
- [[Apart_1]] - `case_of` [EXTRACTED]
- [[Clearance]] - `references` [EXTRACTED]
- [[Cutting]] - `case_of` [EXTRACTED]
- [[Touching_1]] - `case_of` [EXTRACTED]
- [[Unknown_7]] - `case_of` [EXTRACTED]
- [[dfm.h]] - `contains` [EXTRACTED]
- [[to_string()_8]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_440