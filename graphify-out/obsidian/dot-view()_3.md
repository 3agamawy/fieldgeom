---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L716"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .view()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::view` · in [[service.cpp]] · [apps/service/service.cpp:716](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:716)

```cpp
  // ------------------------------------------------------------------ questions
  static std::string view(Model& m) {
    const api::Document::Now now = m.doc()->now();
    const std::lock_guard<std::mutex> lock(m.mutex);
    if (m.view.empty() || m.view_state != now.state) {
      m.view = view_json(*now.scene);
      m.view_state = now.state;
    }
    return m.view;
  }
```
<!-- context:end -->

## Connections
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[view_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122