---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 32"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# Work

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:126](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:126)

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
- [[dot-result()_3]] - `references` [EXTRACTED]
- [[EvalJob]] - `references` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[SurfaceJob]] - `references` [EXTRACTED]
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[eval_1]] - `defines` [EXTRACTED]
- [[id_13]] - `defines` [EXTRACTED]
- [[impl_]] - `references` [EXTRACTED]
- [[kind_21]] - `defines` [EXTRACTED]
- [[map_pack()]] - `references` [EXTRACTED]
- [[mesh]] - `defines` [EXTRACTED]
- [[model_18]] - `defines` [EXTRACTED]
- [[mutex_13]] - `defines` [EXTRACTED]
- [[mutex_6]] - `references` [EXTRACTED]
- [[name_27]] - `defines` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_24]] - `references` [EXTRACTED]
- [[string_71]] - `references` [EXTRACTED]
- [[surface_14]] - `defines` [EXTRACTED]
- [[uint64_t_24]] - `references` [EXTRACTED]
- [[unique_ptr_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32