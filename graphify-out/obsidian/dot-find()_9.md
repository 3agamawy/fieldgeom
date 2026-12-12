---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L608"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::find` · in [[service.cpp]] · [apps/service/service.cpp:608](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:608)

```cpp
  // ------------------------------------------------------------------ models and jobs
  template <typename T>
  std::shared_ptr<T> find(const std::map<std::uint64_t, std::shared_ptr<T>>& in, const Request& q) {
    const std::string text = q.matches[1];
    std::uint64_t id = 0;
    std::from_chars(text.data(), text.data() + text.size(), id);
    const std::lock_guard<std::mutex> lock(mutex);
    const auto it = in.find(id);
    if (it == in.end()) throw Refused(404, "there is no such model or job");
    return it->second;
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-add()_22]] - `calls` [EXTRACTED]
- [[dot-dfm()_1]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[map_1]] - `references` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[uint64_t_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122