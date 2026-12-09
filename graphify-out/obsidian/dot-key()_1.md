---
source_file: "apps/service/service.h"
type: "code"
community: "Community 230"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# .key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::key` · in [[service.h]] · [apps/service/service.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:56)

```cpp
  const std::string& key() const;  // what a request must carry, as X-FG-Key or in the cookie
```

Defined at [apps/service/service.cpp:821](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:821):

```cpp
const std::string& Service::key() const { return impl_->key; }
```
<!-- context:end -->

## Connections
- [[dot-SetUp()]] - `calls` [INFERRED]
- [[Service]] - `method` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_8]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_230