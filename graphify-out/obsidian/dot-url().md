---
source_file: "apps/service/service.h"
type: "code"
community: "Community 245"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_245
---

# .url()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::url` · in [[service.h]] · [apps/service/service.h:54](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:54)

```cpp
  const std::string& key() const;  // what a request must carry, as X-FG-Key or in the cookie
  std::string url() const;         // for the browser, with the key
```

Defined at [apps/service/service.cpp:722](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:722):

```cpp
std::string Service::url() const {
  return "http://127.0.0.1:" + std::to_string(impl_->port) + "/?key=" + impl_->key;
}
```
<!-- context:end -->

## Connections
- [[Service]] - `method` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_245