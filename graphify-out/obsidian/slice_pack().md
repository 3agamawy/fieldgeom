---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L278"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# slice_pack()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:278](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:278)

```cpp
std::string slice_pack(std::span<const eval::Sample> samples, const api::GpuUse& use,
                       Model& model) {
  Pack pack;
  add_samples(pack, samples, model);
  JsonWriter w;
  w.begin_object();
  gpu_json(w, use);
  w.end_object();
  return pack.take(w.take());
}
```
<!-- context:end -->

## Connections
- [[dot-result()_3]] - `calls` [EXTRACTED]
- [[dot-take()_7]] - `calls` [INFERRED]
- [[GpuUse_4]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Sample_14]] - `references` [EXTRACTED]
- [[add_samples()]] - `calls` [EXTRACTED]
- [[gpu_json()]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[span_11]] - `references` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171