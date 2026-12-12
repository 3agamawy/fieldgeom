---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L152"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# Work

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:152](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:152)

```cpp
// A job whose result the page fetches.
struct Work {
  std::uint64_t id = 0;
  const char* kind = "";
  std::shared_ptr<Model> model;
  std::unique_ptr<api::SurfaceJob> surface;
  std::unique_ptr<api::EvalJob> eval;        // a cut
  std::unique_ptr<api::ScanJob> scan;        // a map: a scan against the part
  std::unique_ptr<api::DirectJob> direct;    // a picture straight from the field (plan A)
  std::unique_ptr<api::WitnessJob> witness;  // the points on the surface (plan B)
  std::unique_ptr<api::DfmJob> dfm;          // a question about making the part
  std::string name;                          // of the file of a map
  // The state of the model's document the job was started on, and that scene. A result whose
  // number is not the document's is stale: "dirty, re-check needed" (docs/DECISIONS.md, U50).
  std::uint64_t made_on = 0;
  std::shared_ptr<const api::Scene> scene;
  std::mutex mutex;

  api::Job& job() const {
    if (surface != nullptr) return *surface;
    if (scan != nullptr) return *scan;
    if (direct != nullptr) return *direct;
    if (witness != nullptr) return *witness;
    if (dfm != nullptr) return *dfm;
    return *eval;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-add()_22]] - `references` [EXTRACTED]
- [[dot-begin()_1]] - `references` [EXTRACTED]
- [[dot-drop()_2]] - `references` [EXTRACTED]
- [[dot-job()]] - `method` [EXTRACTED]
- [[dot-look()_2]] - `references` [EXTRACTED]
- [[dot-picture()_3]] - `references` [EXTRACTED]
- [[dot-result()_3]] - `references` [EXTRACTED]
- [[DfmJob]] - `references` [EXTRACTED]
- [[DirectJob]] - `references` [EXTRACTED]
- [[EvalJob]] - `references` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[ScanJob]] - `references` [EXTRACTED]
- [[Scene_4]] - `references` [EXTRACTED]
- [[SurfaceJob]] - `references` [EXTRACTED]
- [[WitnessJob]] - `references` [EXTRACTED]
- [[dfm]] - `defines` [EXTRACTED]
- [[dfm_pack()]] - `references` [EXTRACTED]
- [[direct_1]] - `defines` [EXTRACTED]
- [[direct_pack()]] - `references` [EXTRACTED]
- [[eval]] - `defines` [EXTRACTED]
- [[id_6]] - `defines` [EXTRACTED]
- [[impl_]] - `references` [EXTRACTED]
- [[kind_10]] - `defines` [EXTRACTED]
- [[made_on]] - `defines` [EXTRACTED]
- [[map_pack()]] - `references` [EXTRACTED]
- [[model_12]] - `defines` [EXTRACTED]
- [[mutex_13]] - `defines` [EXTRACTED]
- [[mutex_3]] - `references` [EXTRACTED]
- [[name_17]] - `defines` [EXTRACTED]
- [[scan]] - `defines` [EXTRACTED]
- [[scene_12]] - `defines` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[surface_10]] - `defines` [EXTRACTED]
- [[uint64_t_5]] - `references` [EXTRACTED]
- [[unique_ptr_4]] - `references` [EXTRACTED]
- [[witness_2]] - `defines` [EXTRACTED]
- [[witness_pack()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171