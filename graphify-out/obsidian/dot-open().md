---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 32"
location: "L392"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# .open()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::open` · in [[service.cpp]] · [apps/service/service.cpp:392](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:392)

```cpp
  std::string open(const Request& q) {
    auto m = std::make_shared<Model>();
    m->name = std::string(io::base_name(q.get_param_value("name")));  // a label, never a path
    if (m->name.empty()) m->name = "model";
    m->bytes = q.body.size();
    const std::lock_guard<std::mutex> lock(mutex);
    if (models.size() >= kMostModels) throw Refused(429, "too many models are open: close one");
    m->load = engine->load(std::make_unique<io::MemorySource>(m->name, q.body));
    m->id = next++;
    models.emplace(m->id, m);
    return id_json(m->id);
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[Request_1]] - `references` [EXTRACTED]
- [[id_json()]] - `calls` [EXTRACTED]
- [[impl__1]] - `method` [EXTRACTED]
- [[string_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32