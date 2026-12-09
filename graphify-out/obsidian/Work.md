---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 67"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# Work

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:127](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:127)

```cpp
// A job whose result the page fetches.
struct Work {
  std::uint64_t id = 0;
  const char* kind = "";
  std::shared_ptr<Model> model;
  std::unique_ptr<api::SurfaceJob> surface;
  std::unique_ptr<api::EvalJob> eval;  // a cut or a map
  io::TriangleMesh mesh;               // of a map
  std::string name;                    // of its file
  std::mutex mutex;

  api::Job& job() const {
    return surface != nullptr ? static_cast<api::Job&>(*surface) : static_cast<api::Job&>(*eval);
  }
};
```
<!-- context:end -->

## Connections
- [[dot-add()_17]] - `references` [EXTRACTED]
- [[dot-drop()_1]] - `references` [EXTRACTED]
- [[dot-job()]] - `method` [EXTRACTED]
- [[dot-look()_2]] - `references` [EXTRACTED]
- [[dot-picture()_2]] - `references` [EXTRACTED]
- [[dot-result()_3]] - `references` [EXTRACTED]
- [[EvalJob]] - `references` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[SurfaceJob]] - `references` [EXTRACTED]
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[eval_1]] - `defines` [EXTRACTED]
- [[id_17]] - `defines` [EXTRACTED]
- [[impl_]] - `references` [EXTRACTED]
- [[kind_27]] - `defines` [EXTRACTED]
- [[map_pack()]] - `references` [EXTRACTED]
- [[mesh_1]] - `defines` [EXTRACTED]
- [[model_29]] - `defines` [EXTRACTED]
- [[mutex_15]] - `defines` [EXTRACTED]
- [[mutex_7]] - `references` [EXTRACTED]
- [[name_34]] - `defines` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_3]] - `references` [EXTRACTED]
- [[string_7]] - `references` [EXTRACTED]
- [[surface_25]] - `defines` [EXTRACTED]
- [[uint64_t_38]] - `references` [EXTRACTED]
- [[unique_ptr_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67