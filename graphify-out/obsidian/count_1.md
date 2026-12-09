---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L209"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# count

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:209](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:209)

```cpp
  float floor = kFar;       // none of the balls that need a closer look has less clearance
  float rest = kFar;        // nor has any other ball that was not asked about
  std::uint32_t count = 0;  // of those that need it. More than kMost: the pose is done anew
```
<!-- context:end -->

## Connections
- [[Later]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111