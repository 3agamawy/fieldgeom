---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 67"
location: "L104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# Model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:104](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:104)

```cpp
struct Model {
  std::uint64_t id = 0;
  std::string name;
  std::uint64_t bytes = 0;
  std::unique_ptr<api::LoadJob> load;
  std::mutex mutex;  // for what follows, and for waiting on the job
  cli::PatchTable table;
  std::string view;

  std::shared_ptr<const api::Scene> scene() {
    if (load->progress().state != api::JobState::Succeeded) throw Refused(409, "not loaded");
    const std::lock_guard<std::mutex> lock(mutex);
    load->wait();
    return load->scene();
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
- [[dot-close()_1]] - `references` [EXTRACTED]
- [[dot-deviation()]] - `references` [EXTRACTED]
- [[dot-face()_5]] - `references` [EXTRACTED]
- [[dot-look()_2]] - `references` [EXTRACTED]
- [[dot-patches()_2]] - `references` [EXTRACTED]
- [[dot-pick()]] - `references` [EXTRACTED]
- [[dot-probe()_3]] - `references` [EXTRACTED]
- [[dot-scene()_1]] - `method` [EXTRACTED]
- [[dot-slice()]] - `references` [EXTRACTED]
- [[dot-solid()_2]] - `method` [EXTRACTED]
- [[dot-surface()_6]] - `references` [EXTRACTED]
- [[dot-view()_2]] - `references` [EXTRACTED]
- [[LoadJob]] - `references` [EXTRACTED]
- [[PatchTable]] - `references` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[add_samples()]] - `references` [EXTRACTED]
- [[bytes_1]] - `defines` [EXTRACTED]
- [[id_16]] - `defines` [EXTRACTED]
- [[impl_]] - `references` [EXTRACTED]
- [[load_1]] - `defines` [EXTRACTED]
- [[mutex_14]] - `defines` [EXTRACTED]
- [[mutex_7]] - `references` [EXTRACTED]
- [[name_33]] - `defines` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[slice_pack()]] - `references` [EXTRACTED]
- [[string_7]] - `references` [EXTRACTED]
- [[surface_pack()]] - `references` [EXTRACTED]
- [[table_1]] - `defines` [EXTRACTED]
- [[uint64_t_38]] - `references` [EXTRACTED]
- [[unique_ptr_16]] - `references` [EXTRACTED]
- [[view_17]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67