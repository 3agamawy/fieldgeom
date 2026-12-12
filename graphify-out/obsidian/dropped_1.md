---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 384"
location: "L121"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_384
---

# dropped

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.h]] · [include/fieldgeom/view/witness.h:121](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:121)

```cpp
  bool done = false;          // false: cancelled or too many cells. The cache is as it was
  std::uint64_t cells = 0;    // cells that were filled again
  std::uint64_t dropped = 0;  // witnesses that were thrown away
```
<!-- context:end -->

## Connections
- [[Refilled]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_384