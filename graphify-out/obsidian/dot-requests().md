---
source_file: "apps/service/service.h"
type: "code"
community: "Community 122"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .requests()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::requests` · in [[service.h]] · [apps/service/service.h:97](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:97)

```cpp
  // Every request the service answers, as "METHOD path" with ID for a number.
  const std::vector<std::string>& requests() const;
```

Defined at [apps/service/service.cpp:1417](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1417):

```cpp
const std::vector<std::string>& Service::requests() const { return impl_->listed; }
```
<!-- context:end -->

## Connections
- [[Service]] - `method` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[vector_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122