---
source_file: "apps/service/service.h"
type: "code"
community: "Community 230"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# .wait()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::wait` · in [[service.h]] · [apps/service/service.h:49](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:49)

```cpp
  bool start();  // false: the port is taken. Answers come from threads of its own
  void wait();   // until somebody calls stop()
```

Defined at [apps/service/service.cpp:811](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:811):

```cpp
void Service::wait() {
  if (impl_->thread.joinable()) impl_->thread.join();
}
```
<!-- context:end -->

## Connections
- [[Service]] - `method` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_230