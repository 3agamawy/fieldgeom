---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 394"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_394
---

# CreaseKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::CreaseKind` · in [[export.h]] · [include/fieldgeom/mesh/export.h:88](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:88)

```cpp
// ------------------------------------------------------------------------------------- creases
enum class CreaseKind : std::uint8_t {
  Smooth,   // the two faces have the same normal there: no crease, only a change of record
  Convex,   // an outside edge: the material is the narrow side
  Concave,  // an inside edge: the air is the narrow side. A tool leaves a round here
  Mixed     // of a whole edge: its points are not all of one kind
};
```
<!-- context:end -->

## Connections
- [[Concave]] - `case_of` [EXTRACTED]
- [[Convex]] - `case_of` [EXTRACTED]
- [[Crease]] - `references` [EXTRACTED]
- [[CreasePoint]] - `references` [EXTRACTED]
- [[Mixed]] - `case_of` [EXTRACTED]
- [[Smooth]] - `case_of` [EXTRACTED]
- [[export.h]] - `contains` [EXTRACTED]
- [[to_string()_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_394