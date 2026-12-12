---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L749"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .stepped()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::stepped` · in [[service.cpp]] · [apps/service/service.cpp:749](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:749)

```cpp
  // After a step of the document: where it stands, and how long the step took. The scene that
  // was left gives its bricks back. Nothing is read from disk and the model keeps its number.
  std::string stepped(Model& m, const std::shared_ptr<const api::Scene>& before,
                      std::chrono::steady_clock::time_point start) {
    const double seconds =
        std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    const std::shared_ptr<api::Document> doc = m.doc();
    const api::Document::Now now = doc->now();
    if (now.scene != before) engine->forget(before);
    JsonWriter w;
    w.begin_object(true);
    w.key("state").count(now.state);
    w.key("at").count(doc->at());
    w.key("size").count(doc->size());
    w.key("seconds").number(seconds);
    w.end_object();
    return w.take();
  }
```
<!-- context:end -->

## Connections
- [[dot-edit()_2]] - `calls` [EXTRACTED]
- [[dot-set()_3]] - `calls` [EXTRACTED]
- [[dot-undo()_3]] - `calls` [EXTRACTED]
- [[Document]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Scene_4]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [INFERRED]
- [[impl_]] - `method` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[time_point]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122