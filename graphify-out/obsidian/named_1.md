---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 138"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_138
---

# named

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.h]] · [include/fieldgeom/view/witness.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:62)

```cpp
  // The face the field named at the point when the witness was made. `patch` is another one
  // only on an edge. Which witnesses are asked for their ends goes by this one, so that a cache
  // filled again after an edit asks the same witnesses as a new cache would.
  eval::PatchId named;
```
<!-- context:end -->

## Connections
- [[Witness]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_138