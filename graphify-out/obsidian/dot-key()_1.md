---
source_file: "apps/service/service.h"
type: "code"
community: "Community 239"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_239
---

# .key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::key` · in [[service.h]] · [apps/service/service.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:53)

```cpp
  const std::string& key() const;  // what a request must carry, as X-FG-Key or in the cookie
```

Defined at [apps/service/service.cpp:721](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:721):

```cpp
const std::string& Service::key() const { return impl_->key; }
```
<!-- context:end -->

## Connections
- [[dot-SetUp()]] - `calls` [INFERRED]
- [[Service]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [INFERRED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_71]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_239