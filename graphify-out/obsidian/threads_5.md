---
source_file: "apps/service/service.h"
type: "code"
community: "Community 239"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_239
---

# threads

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.h]] · [apps/service/service.h:36](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:36)

```cpp
  std::string web;       // folder with the page. Empty: none
  int port = 0;          // 0: any free one
  unsigned threads = 1;  // for the engine's jobs
```
<!-- context:end -->

## Connections
- [[Config]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_239