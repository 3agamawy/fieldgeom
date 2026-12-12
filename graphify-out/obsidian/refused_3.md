---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 401"
location: "L131"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_401
---

# refused

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:131](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:131)

```cpp
  Vec3 tool_way;                // of length 1: the axis of the tool
  std::vector<Corner> corners;  // the ones refused first, then by radius
  std::uint32_t refused = 0;
```
<!-- context:end -->

## Connections
- [[Corners]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_401