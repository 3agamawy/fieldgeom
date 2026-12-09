---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 305"
location: "L309"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_305
---

# .refuse()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::refuse` · in [[service.cpp]] · [apps/service/service.cpp:309](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:309)

```cpp
  // ------------------------------------------------------------------ who may ask
  static bool refuse(Response& r) {
    r.status = 403;
    r.set_header("Connection", "close");  // what else was sent is not read
    r.set_content("{\"error\":\"open the viewer with its start link\"}", "application/json");
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-guard()]] - `calls` [EXTRACTED]
- [[Response]] - `references` [EXTRACTED]
- [[impl__1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_305