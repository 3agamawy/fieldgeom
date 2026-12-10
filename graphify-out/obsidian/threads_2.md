---
source_file: "apps/service/service.h"
type: "code"
community: "Community 230"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# threads

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.h]] · [apps/service/service.h:42](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:42)

```cpp
  std::string listen;    // the address others reach this computer at. Empty: this computer only
  int port = 0;          // 0: any free one
  unsigned threads = 1;  // for the engine's jobs
```
<!-- context:end -->

## Connections
- [[Config]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_230