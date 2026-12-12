---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L830"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .record()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::record` · in [[service.cpp]] · [apps/service/service.cpp:830](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:830)

```cpp
  // The 64-bit record of a face that results name: every part of it, the placement it stands
  // for, and the feature that owns the face.
  static std::string record(Model& m, const Request& q) {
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
    w.begin_object();
    w.key("record").text(to_text(patch));  // 16 hexadecimal digits: all 64 bits
    w.key("node").count(patch.node());
    w.key("face").count(patch.face());
    w.key("placement").count(patch.instance());
    w.key("path").begin_array(true);
    if (patch.instance() < scene->program->instances.size()) {
      for (const graph::NodeId id : scene->program->instances[patch.instance()].path) {
        w.count(id.v);
      }
    }
    w.end_array();
    const graph::Owner owner =
        graph::owner_of(scene->features, scene->graph, {graph::NodeId{patch.node()}, patch.face()});
    const graph::Feature* feature = scene->features.find(owner.feature);
    w.key("feature");
    if (feature == nullptr) {
      w.null();
    } else {
      w.begin_object(true);
      w.key("id").count(feature->id.v);
      w.key("name").text(feature->name);
      w.key("kind").text(feature->kind);
      w.key("role").text(owner.role);
      w.key("number").count(owner.number);
      w.end_object();
    }
    w.key("is");
    cli::patch_json(*scene, patch, w);
    w.end_object();
    return w.take();
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-instance()]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Features]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122