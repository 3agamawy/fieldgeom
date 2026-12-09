---
source_file: "apps/service/service.h"
type: "code"
community: "Community 150"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_150
---

# .port()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::port` · in [[service.h]] · [apps/service/service.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:59)

```cpp
  int port() const;
```

Defined at [apps/service/service.cpp:831](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:831):

```cpp
int Service::port() const { return impl_->port; }
```
<!-- context:end -->

## Connections
- [[dot-SetUp()]] - `calls` [INFERRED]
- [[Service]] - `method` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_150