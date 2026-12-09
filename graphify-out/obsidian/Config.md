---
source_file: "apps/service/service.h"
type: "code"
community: "Community 230"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# Config

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Config` · in [[service.h]] · [apps/service/service.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:35)

```cpp
struct Config {
  std::string web;       // folder with the page. Empty: none
  std::string listen;    // the address others reach this computer at. Empty: this computer only
  int port = 0;          // 0: any free one
  unsigned threads = 1;  // for the engine's jobs
  bool gpu = false;
  std::size_t most_bytes = std::size_t{512} << 20;  // of one file
};
```
<!-- context:end -->

## Connections
- [[dot-Impl()_1]] - `references` [EXTRACTED]
- [[ServiceService()]] - `references` [EXTRACTED]
- [[gpu_1]] - `defines` [EXTRACTED]
- [[impl_]] - `references` [EXTRACTED]
- [[listen]] - `defines` [EXTRACTED]
- [[most_bytes]] - `defines` [EXTRACTED]
- [[port_1]] - `defines` [EXTRACTED]
- [[service.h]] - `contains` [EXTRACTED]
- [[size_t_23]] - `references` [EXTRACTED]
- [[string_48]] - `references` [EXTRACTED]
- [[threads_2]] - `defines` [EXTRACTED]
- [[web_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_230