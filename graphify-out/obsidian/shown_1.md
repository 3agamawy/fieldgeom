---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 141"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# shown

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.h]] · [include/fieldgeom/feature/edit.h:106](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:106)

```cpp
  std::vector<PatchId> touched;  // ambiguous: the faces the edit reaches, sorted by their bits
  std::uint32_t places = 0;      // places looked at on the new wall
  std::uint32_t shown = 0;       // of them, on the part and named as the edit's own face
```
<!-- context:end -->

## Connections
- [[RoundStatus]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141