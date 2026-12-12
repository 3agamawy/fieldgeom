---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 141"
location: "L105"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# places

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.h]] · [include/fieldgeom/feature/edit.h:105](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:105)

```cpp
  std::string reason;            // empty for ok
  std::vector<PatchId> touched;  // ambiguous: the faces the edit reaches, sorted by their bits
  std::uint32_t places = 0;      // places looked at on the new wall
```
<!-- context:end -->

## Connections
- [[RoundStatus]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141