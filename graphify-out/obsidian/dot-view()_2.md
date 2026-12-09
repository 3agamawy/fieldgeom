---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 215"
location: "L424"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_215
---

# .view()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::view` · in [[service.cpp]] · [apps/service/service.cpp:424](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:424)

```cpp
  // ------------------------------------------------------------------ questions
  static std::string view(Model& m) {
    const std::shared_ptr<const api::Scene> scene = m.scene();
    const std::lock_guard<std::mutex> lock(m.mutex);
    if (m.view.empty()) m.view = view_json(*scene);
    return m.view;
  }
```
<!-- context:end -->

## Connections
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[impl__1]] - `method` [EXTRACTED]
- [[string_64]] - `references` [EXTRACTED]
- [[view_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_215