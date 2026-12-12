---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 401"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_401
---

# Corners

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::dfm::Corners` · in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:127](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:127)

```cpp
struct Corners {
  double tool_radius = 0.0;
  Vec3 tool_way;                // of length 1: the axis of the tool
  std::vector<Corner> corners;  // the ones refused first, then by radius
  std::uint32_t refused = 0;
  std::uint64_t asked = 0;
};
```
<!-- context:end -->

## Connections
- [[Corner]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[asked_11]] - `defines` [EXTRACTED]
- [[corners_7]] - `defines` [EXTRACTED]
- [[dfm.h]] - `contains` [EXTRACTED]
- [[refused_3]] - `defines` [EXTRACTED]
- [[tool_radius_1]] - `defines` [EXTRACTED]
- [[tool_way]] - `defines` [EXTRACTED]
- [[uint32_t_82]] - `references` [EXTRACTED]
- [[uint64_t_51]] - `references` [EXTRACTED]
- [[vector_118]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_401