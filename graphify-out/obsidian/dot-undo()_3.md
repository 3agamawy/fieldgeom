---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L818"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .undo()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::undo` · in [[service.cpp]] · [apps/service/service.cpp:818](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:818)

```cpp
  std::string undo(Model& m, bool back) {
    const std::shared_ptr<api::Document> doc = m.doc();
    const std::shared_ptr<const api::Scene> before = doc->scene();
    const auto start = std::chrono::steady_clock::now();
    if (!(back ? doc->undo() : doc->redo())) {
      throw Refused(409, back ? "there is nothing to undo" : "there is nothing to redo");
    }
    return stepped(m, before, start);
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[dot-stepped()]] - `calls` [EXTRACTED]
- [[Document]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122