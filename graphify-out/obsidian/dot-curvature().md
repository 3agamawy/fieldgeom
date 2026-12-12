---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L900"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .curvature()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::curvature` · in [[service.cpp]] · [apps/service/service.cpp:900](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:900)

```cpp
  static std::string curvature(Model& m, const Request& q) {
    const std::shared_ptr<const api::Scene> scene = m.solid();
    const JsonValue in = body_of(q);
    JsonWriter w;
    api::write_json(api::curvature(*scene, vec(in.get("point"), "point")), w);
    return w.take();
  }
```
<!-- context:end -->

## Connections
- [[dot-curvature()]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[body_of()]] - `calls` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[vec()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122