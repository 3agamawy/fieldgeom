---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L634"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .look()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::look` · in [[service.cpp]] · [apps/service/service.cpp:634](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:634)

```cpp
  std::shared_ptr<Work> look(const std::shared_ptr<Model>& m, const char* kind,
                             std::vector<Vec3> points) {
    auto work = std::make_shared<Work>();
    work->kind = kind;
    work->model = m;
    eval::EvalOptions options;
    options.within_mm = kLookWithin;
    work->eval = engine->evaluate(m->solid(), std::move(points), options);
    return work;
  }
```
<!-- context:end -->

## Connections
- [[dot-deviation()]] - `calls` [EXTRACTED]
- [[dot-slice()]] - `calls` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[shared_ptr_3]] - `references` [EXTRACTED]
- [[vector_42]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122