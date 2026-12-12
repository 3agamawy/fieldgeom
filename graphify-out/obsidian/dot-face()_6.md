---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L930"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::face` · in [[service.cpp]] · [apps/service/service.cpp:930](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:930)

```cpp
  // The numbers of a face that results name, by its number there (plans/VIEWER_FIXES.md, item 10).
  static std::string face(Model& m, const Request& q) {
    const std::shared_ptr<const api::Scene> scene = m.solid();
    std::size_t number = 0;
    const std::string text = q.get_param_value("patch");
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), number);
    if (error != std::errc{} || end != text.data() + text.size() || number == 0) {
      throw Refused(400, "patch is not the number of a face");
    }
    eval::PatchId patch;
    {
      const std::lock_guard<std::mutex> lock(m.mutex);
      if (number > m.table.list().size()) throw Refused(404, "no result has named that face yet");
      patch = m.table.list()[number - 1];
    }
    JsonWriter w;
    if (!face_json(*scene, patch, w) && !design_face_json(*scene, patch, w)) {
      throw Refused(404, "that face is not a face of the file or of a shape of the design");
    }
    return w.take();
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[design_face_json()]] - `calls` [INFERRED]
- [[face_json()]] - `calls` [INFERRED]
- [[impl_]] - `method` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122