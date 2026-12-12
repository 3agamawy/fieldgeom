---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L1027"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .begin()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::begin` · in [[service.cpp]] · [apps/service/service.cpp:1027](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1027)

```cpp
  // ------------------------------------------------------------------ jobs
  // A job of this model, stamped with the scene and the state it is started on.
  static std::shared_ptr<Work> begin(const std::shared_ptr<Model>& m, const char* kind) {
    const api::Document::Now now = m->doc()->now();
    if (now.scene->program == nullptr) {
      throw Refused(409, "the model has no field: nothing to ask");
    }
    auto work = std::make_shared<Work>();
    work->kind = kind;
    work->model = m;
    work->scene = now.scene;
    work->made_on = now.state;
    return work;
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-close()_2]] - `calls` [EXTRACTED]
- [[dot-deviation()]] - `calls` [EXTRACTED]
- [[dot-dfm()_1]] - `calls` [EXTRACTED]
- [[dot-direct()]] - `calls` [EXTRACTED]
- [[dot-look()_2]] - `calls` [EXTRACTED]
- [[dot-surface()_6]] - `calls` [EXTRACTED]
- [[dot-witnesses()_1]] - `calls` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122