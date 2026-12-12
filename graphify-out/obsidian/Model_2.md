---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# Model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:110](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:110)

```cpp
struct Model {
  std::uint64_t id = 0;
  std::string name;
  std::uint64_t bytes = 0;
  std::unique_ptr<api::LoadJob> load;
  std::mutex mutex;  // for what follows, and for waiting on the job
  cli::PatchTable table;
  std::string view;
  std::uint64_t view_state = 0;  // the state of the document `view` was written on
  // The model with its edits (fieldgeom/api/document.h). Made when the loaded model is first
  // asked for. Every request asks the scene the document is on now.
  std::shared_ptr<api::Document> document;
  // What the two other ways to a picture keep between requests, each with the scene it is of:
  // plan A's coarse cells, and plan B's points.
  std::shared_ptr<const view::Occupancy> occupancy;
  std::shared_ptr<const api::Scene> occupancy_of;
  std::shared_ptr<const view::WitnessCache> witnesses;
  std::shared_ptr<const api::Scene> witnesses_of;

  std::shared_ptr<api::Document> doc() {
    if (load->progress().state != api::JobState::Succeeded) throw Refused(409, "not loaded");
    const std::lock_guard<std::mutex> lock(mutex);
    if (document == nullptr) {
      load->wait();
      document = api::Document::open(load->scene());
    }
    return document;
  }
  std::shared_ptr<const api::Scene> scene() { return doc()->scene(); }
  // 0 for a model that is not loaded yet.
  std::uint64_t state() {
    if (load->progress().state != api::JobState::Succeeded) return 0;
    return doc()->state();
  }
  std::shared_ptr<const api::Scene> solid() {
    std::shared_ptr<const api::Scene> s = scene();
    if (s->program == nullptr) throw Refused(409, "the model has no field: nothing to ask");
    return s;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-begin()_1]] - `references` [EXTRACTED]
- [[dot-close()_2]] - `references` [EXTRACTED]
- [[dot-curvature()]] - `references` [EXTRACTED]
- [[dot-deviation()]] - `references` [EXTRACTED]
- [[dot-dfm()_1]] - `references` [EXTRACTED]
- [[dot-direct()]] - `references` [EXTRACTED]
- [[dot-doc()]] - `method` [EXTRACTED]
- [[dot-document()_1]] - `references` [EXTRACTED]
- [[dot-edit()_2]] - `references` [EXTRACTED]
- [[dot-face()_6]] - `references` [EXTRACTED]
- [[dot-fingerprint()]] - `references` [EXTRACTED]
- [[dot-look()_2]] - `references` [EXTRACTED]
- [[dot-patches()_2]] - `references` [EXTRACTED]
- [[dot-pick()]] - `references` [EXTRACTED]
- [[dot-probe()_5]] - `references` [EXTRACTED]
- [[dot-record()]] - `references` [EXTRACTED]
- [[dot-scene()_2]] - `method` [EXTRACTED]
- [[dot-set()_3]] - `references` [EXTRACTED]
- [[dot-slice()]] - `references` [EXTRACTED]
- [[dot-solid()_2]] - `method` [EXTRACTED]
- [[dot-state()_1]] - `method` [EXTRACTED]
- [[dot-stepped()]] - `references` [EXTRACTED]
- [[dot-surface()_6]] - `references` [EXTRACTED]
- [[dot-undo()_3]] - `references` [EXTRACTED]
- [[dot-view()_3]] - `references` [EXTRACTED]
- [[dot-witnesses()_1]] - `references` [EXTRACTED]
- [[Document]] - `references` [EXTRACTED]
- [[LoadJob]] - `references` [EXTRACTED]
- [[Occupancy]] - `references` [EXTRACTED]
- [[PatchTable]] - `references` [EXTRACTED]
- [[Scene_4]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[add_samples()]] - `references` [EXTRACTED]
- [[bytes]] - `defines` [EXTRACTED]
- [[document_1]] - `defines` [EXTRACTED]
- [[id_2]] - `defines` [EXTRACTED]
- [[impl_]] - `references` [EXTRACTED]
- [[load]] - `defines` [EXTRACTED]
- [[mutex_10]] - `defines` [EXTRACTED]
- [[mutex_3]] - `references` [EXTRACTED]
- [[name_7]] - `defines` [EXTRACTED]
- [[occupancy_1]] - `defines` [EXTRACTED]
- [[occupancy_of]] - `defines` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[slice_pack()]] - `references` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[surface_pack()]] - `references` [EXTRACTED]
- [[table_1]] - `defines` [EXTRACTED]
- [[uint64_t_5]] - `references` [EXTRACTED]
- [[unique_ptr_4]] - `references` [EXTRACTED]
- [[view_5]] - `defines` [EXTRACTED]
- [[view_state]] - `defines` [EXTRACTED]
- [[witnesses]] - `defines` [EXTRACTED]
- [[witnesses_of]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122