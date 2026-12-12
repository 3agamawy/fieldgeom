---
source_file: "include/fieldgeom/api/checks.h"
type: "code"
community: "Community 423"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_423
---

# DfmCheck

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DfmCheck` · in [[checks.h]] · [include/fieldgeom/api/checks.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/checks.h:55)

```cpp
// ------------------------------------------------- #11: questions about making the part
enum class DfmCheck : std::uint8_t { Walls, Corners, Reach, Clearance };
```
<!-- context:end -->

## Connections
- [[Clearance_5]] - `case_of` [EXTRACTED]
- [[Corners_8]] - `case_of` [EXTRACTED]
- [[DfmReport]] - `references` [EXTRACTED]
- [[DfmRequest]] - `references` [EXTRACTED]
- [[Reach_12]] - `case_of` [EXTRACTED]
- [[Walls_4]] - `case_of` [EXTRACTED]
- [[checks.h]] - `contains` [EXTRACTED]
- [[dfm_check()]] - `references` [EXTRACTED]
- [[to_string()_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_423