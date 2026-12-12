---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L1041"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::surface` · in [[service.cpp]] · [apps/service/service.cpp:1041](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1041)

```cpp
  // Today's path to a picture: the triangles (api::SurfacePath::Mesh).
  std::string surface(const std::shared_ptr<Model>& m, const Request& q) {
    const JsonValue in = body_of(q);
    mesh::SurfaceOptions options;
    if (in.get("tolerance") != nullptr)
      options.tolerance = number(in.get("tolerance"), "tolerance");
    std::shared_ptr<Work> work = begin(m, "surface");
    work->surface = engine->surface(work->scene, options);
    return add(std::move(work));
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_22]] - `calls` [EXTRACTED]
- [[dot-begin()_1]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[body_of()]] - `calls` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[number()_2]] - `calls` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122