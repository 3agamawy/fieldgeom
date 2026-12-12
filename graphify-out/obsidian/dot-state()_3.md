---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L628"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .state()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::state` · in [[service.cpp]] · [apps/service/service.cpp:628](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:628)

```cpp
  std::string state() {
    const std::lock_guard<std::mutex> lock(mutex);
    JsonWriter w;
    const auto progress = [&](const api::Job& job) {
      const api::JobProgress p = job.progress();
      w.key("state").text(api::to_string(p.state));
      w.key("stage").text(p.stage);
      w.key("fraction").number(p.fraction);
      w.key("failure").text(p.state == api::JobState::Failed ? job.failure() : "");
      w.end_object();
    };
    w.begin_object();
    w.key("models").begin_array();
    for (const auto& [id, m] : models) {
      w.begin_object(true);
      w.key("id").count(id);
      w.key("name").text(m->name);
      w.key("bytes").count(m->bytes);
      // Goes up with every edit, undo and redo. A result made on another number is stale.
      w.key("change").count(m->state());
      progress(*m->load);
    }
    w.end_array();
    w.key("jobs").begin_array();
    for (const auto& [id, work] : works) {
      w.begin_object(true);
      w.key("id").count(id);
      w.key("model").count(work->model->id);
      w.key("kind").text(work->kind);
      if (work->surface != nullptr) {  // pictures shown while it draws
        std::uint64_t pictures = 0;
        work->surface->picture(&pictures);
        w.key("pictures").count(pictures);
      }
      // Never hidden and never run again by itself: the page marks it "re-check needed".
      w.key("made_on").count(work->made_on);
      w.key("stale").flag(work->made_on != work->model->state());
      progress(work->job());
    }
    w.end_array();
    // What the bricks of the open files take of what they may.
    const api::MemoryUse m = engine->memory();
    w.key("memory").begin_object(true);
    w.key("used").count(m.used);
    w.key("allowed").count(m.allowed);
    w.key("from").text(m.from);
    w.end_object();
    w.end_object();
    return w.take();
  }
```
<!-- context:end -->

## Connections
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[dot-state()_3]] - `calls` [EXTRACTED]
- [[Job]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[impl_]] - `method` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122