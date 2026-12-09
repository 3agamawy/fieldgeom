---
source_file: "apps/service/service.h"
type: "code"
community: "Community 239"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_239
---

# .port()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::port` · in [[service.h]] · [apps/service/service.h:52](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:52)

```cpp
  int port() const;
```

Defined at [apps/service/service.cpp:721](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:721):

```cpp
int Service::port() const { return impl_->port; }
```
<!-- context:end -->

## Connections
- [[dot-SetUp()]] - `calls` [INFERRED]
- [[Service]] - `method` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_239