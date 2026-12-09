---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 32"
location: "L431"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# .patches()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::patches` · in [[service.cpp]] · [apps/service/service.cpp:431](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:431)

```cpp
  static std::string patches(Model& m, const Request& q) {
    const std::shared_ptr<const api::Scene> scene = m.solid();
    std::size_t from = 1;
    const std::string text = q.get_param_value("from");
    std::from_chars(text.data(), text.data() + text.size(), from);
    std::vector<eval::PatchId> list;
    {
      const std::lock_guard<std::mutex> lock(m.mutex);
      list = m.table.list();
    }
    JsonWriter w;
    w.begin_object();
    w.key("patches").begin_array();
    for (std::size_t i = std::max<std::size_t>(from, 1); i <= list.size(); ++i) {
      cli::patch_json(*scene, list[i - 1], w);
    }
    w.end_array();
    w.end_object();
    return w.take();
  }
```
<!-- context:end -->

## Connections
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request_1]] - `references` [EXTRACTED]
- [[impl__1]] - `method` [EXTRACTED]
- [[string_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32