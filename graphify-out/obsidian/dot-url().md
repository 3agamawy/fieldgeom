---
source_file: "apps/service/service.h"
type: "code"
community: "Community 122"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .url()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::url` · in [[service.h]] · [apps/service/service.h:99](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:99)

```cpp
  const std::string& key() const;  // what a request must carry, as X-FG-Key or in the cookie
  std::string url() const;         // for the browser, with the key
```

Defined at [apps/service/service.cpp:1419](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1419):

```cpp
std::string Service::url() const {
  return "http://" + impl_->address() + ":" + std::to_string(impl_->port) + "/?key=" + impl_->key;
}
```
<!-- context:end -->

## Connections
- [[dot-address()]] - `calls` [EXTRACTED]
- [[dot-banner()]] - `calls` [EXTRACTED]
- [[Service]] - `method` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122