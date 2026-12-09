---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 32"
location: "L527"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# .surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::surface` · in [[service.cpp]] · [apps/service/service.cpp:527](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:527)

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
- [[dot-add()_15]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request_1]] - `references` [EXTRACTED]
- [[body_of()]] - `calls` [EXTRACTED]
- [[impl__1]] - `method` [EXTRACTED]
- [[number()_6]] - `calls` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]
- [[string_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32