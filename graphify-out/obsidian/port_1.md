---
source_file: "apps/service/service.h"
type: "code"
community: "Community 236"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_236
---

# port

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.h]] · [apps/service/service.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:38)

```cpp
  std::string web;       // folder with the page. Empty: none
  std::string listen;    // the address others reach this computer at. Empty: this computer only
  int port = 0;          // 0: any free one
```
<!-- context:end -->

## Connections
- [[Config]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_236