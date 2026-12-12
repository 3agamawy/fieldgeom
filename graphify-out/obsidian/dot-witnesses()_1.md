---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L1098"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .witnesses()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::witnesses` · in [[service.cpp]] · [apps/service/service.cpp:1098](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1098)

```cpp
  // Plan B: the points on the surface (api::SurfacePath::Witnesses). After an edit the ones the
  // model has are filled again only where the edit changed something.
  std::string witnesses(const std::shared_ptr<Model>& m, const Request& q) {
    const JsonValue in = body_of(q);
    api::WitnessRequest asked;
    if (in.get("spacing") != nullptr) {
      asked.options.spacing = number(in.get("spacing"), "spacing");
      if (!(asked.options.spacing > 0.0)) throw Refused(400, "spacing is not above 0");
    }
    asked.options.within_mm = kLookWithin;
    std::shared_ptr<Work> work = begin(m, "witnesses");
    {
      const std::lock_guard<std::mutex> lock(m->mutex);
      const bool same_spacing =
          m->witnesses != nullptr &&
          (asked.options.spacing == 0.0 || asked.options.spacing == m->witnesses->cells.size);
      if (same_spacing) {
        asked.from = m->witnesses;
        asked.before = m->witnesses_of;
      }
    }
    work->witness = engine->witnesses(work->scene, std::move(asked));
    return add(std::move(work));
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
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