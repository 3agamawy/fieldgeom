---
source_file: "apps/service/service.h"
type: "code"
community: "Community 152"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# Config

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Config` · in [[service.h]] · [apps/service/service.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:38)

```cpp
struct Config {
  std::string web;       // folder with the page. Empty: none
  std::string listen;    // the address others reach this computer at. Empty: this computer only
  int port = 0;          // 0: any free one
  unsigned threads = 1;  // for the engine's jobs
  bool gpu = false;
  // The bytes the bricks of all open files may take together. 0: learnt at the start
  // (api::EngineConfig::gpu_memory).
  std::uint64_t gpu_memory = 0;
  // Which solids are searched for a surface that passes through itself
  // (api::EngineConfig::overlap_check).
  brep::OverlapCheck overlap_check = brep::OverlapCheck::All;
  std::size_t most_bytes = std::size_t{512} << 20;  // of one file
};
```
<!-- context:end -->

## Connections
- [[dot-Impl()_1]] - `references` [EXTRACTED]
- [[dot-configure()_1]] - `references` [EXTRACTED]
- [[dot-configure()]] - `references` [EXTRACTED]
- [[dot-configure()_2]] - `references` [EXTRACTED]
- [[OverlapCheck]] - `references` [EXTRACTED]
- [[ServiceService()]] - `references` [EXTRACTED]
- [[gpu_1]] - `defines` [EXTRACTED]
- [[gpu_memory_1]] - `defines` [EXTRACTED]
- [[impl_]] - `references` [EXTRACTED]
- [[listen]] - `defines` [EXTRACTED]
- [[most_bytes]] - `defines` [EXTRACTED]
- [[overlap_check_1]] - `defines` [EXTRACTED]
- [[port_1]] - `defines` [EXTRACTED]
- [[service.h]] - `contains` [EXTRACTED]
- [[size_t_13]] - `references` [EXTRACTED]
- [[string_26]] - `references` [EXTRACTED]
- [[threads_1]] - `defines` [EXTRACTED]
- [[uint64_t_14]] - `references` [EXTRACTED]
- [[web_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152