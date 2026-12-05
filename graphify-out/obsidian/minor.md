---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Engine Facade"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Facade
---

# minor

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.h]] · [include/fieldgeom/api/engine.h:24](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:24)

```cpp
  std::uint16_t major = 0;  // a change here may break clients. 0: nothing is promised yet
  std::uint16_t minor = 1;
```
<!-- context:end -->

## Connections
- [[ApiVersion]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Facade