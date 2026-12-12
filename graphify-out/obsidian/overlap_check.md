---
source_file: "apps/service/service.h"
type: "code"
community: "Community 130"
location: "L80"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_130
---

# overlap_check

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.h]] · [apps/service/service.h:80](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:80)

```cpp
  // Which solids are searched for a surface that passes through itself
  // (api::EngineConfig::overlap_check).
  brep::OverlapCheck overlap_check = brep::OverlapCheck::All;
```
<!-- context:end -->

## Connections
- [[Config]] - `defines` [EXTRACTED]
- [[probe()_1]] - `calls` [INFERRED]
- [[view()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_130