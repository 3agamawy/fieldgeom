---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L621"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::surface` · in [[service.cpp]] · [apps/service/service.cpp:621](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:621)

```cpp
  // ------------------------------------------------------------------ jobs
  std::string surface(const std::shared_ptr<Model>& m, const Request& q) {
    const std::shared_ptr<const api::Scene> scene = m->solid();
    const JsonValue in = body_of(q);
    mesh::SurfaceOptions options;
    if (in.get("tolerance") != nullptr)
      options.tolerance = number(in.get("tolerance"), "tolerance");
    auto work = std::make_shared<Work>();
    work->kind = "surface";
    work->model = m;
    work->surface = engine->surface(scene, options);
    return add(std::move(work));
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_18]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[body_of()]] - `calls` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[number()_2]] - `calls` [EXTRACTED]
- [[shared_ptr_1]] - `references` [EXTRACTED]
- [[string_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122