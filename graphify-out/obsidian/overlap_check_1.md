---
source_file: "apps/service/service.h"
type: "code"
community: "Community 38"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_38
---

# overlap_check

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.h]] · [apps/service/service.h:49](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:49)

```cpp
  // Which solids are searched for a surface that passes through itself
  // (api::EngineConfig::overlap_check).
  brep::OverlapCheck overlap_check = brep::OverlapCheck::All;
```
<!-- context:end -->

## Connections
- [[Config]] - `defines` [EXTRACTED]
- [[probe()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_38