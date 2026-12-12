---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L692"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .close()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::close` · in [[service.cpp]] · [apps/service/service.cpp:692](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:692)

```cpp
  void close(const std::shared_ptr<Model>& m) {
    std::vector<std::shared_ptr<Work>> ending;
    {
      const std::lock_guard<std::mutex> lock(mutex);
      models.erase(m->id);
      for (auto it = works.begin(); it != works.end();) {
        if (it->second->model != m) {
          ++it;
          continue;
        }
        ending.push_back(it->second);
        it = works.erase(it);
      }
    }
    for (const auto& work : ending) work->job().cancel();
    m->load->cancel();
    // Its bricks leave the card. A load that did not finish has no scene.
    if (m->load->wait() == api::JobState::Succeeded) {
      engine->forget(m->load->scene());
      engine->forget(m->scene());
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-begin()_1]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122