---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 141"
location: "L104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# touched

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.h]] · [include/fieldgeom/feature/edit.h:104](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:104)

```cpp
  std::string reason;            // empty for ok
  std::vector<PatchId> touched;  // ambiguous: the faces the edit reaches, sorted by their bits
```
<!-- context:end -->

## Connections
- [[RoundStatus]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141