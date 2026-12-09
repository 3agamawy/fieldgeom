---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L225"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# map_pack()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:225](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:225)

```cpp
std::string map_pack(const Work& work, std::span<const eval::Sample> samples) {
  Pack pack;
  pack.add<float>("points", "f32", singles(work.mesh.points));
  pack.add<std::uint32_t>("triangles", "u32", work.mesh.triangles);
  add_samples(pack, samples, *work.model);
  // The worst place among those with a bound that says something.
  std::size_t worst = samples.size();
  std::uint64_t unknown = 0;
  for (std::size_t i = 0; i < samples.size(); ++i) {
    if (!(samples[i].error_bound <= 10.0 * kLookWithin)) {
      ++unknown;
    } else if (worst == samples.size() ||
               std::abs(samples[i].value) > std::abs(samples[worst].value)) {
      worst = i;
    }
  }
  JsonWriter w;
  w.begin_object();
  w.key("name").text(work.name);
  w.key("unknown").count(unknown);
  if (worst < samples.size()) {
    w.key("worst").number(samples[worst].value);
    w.key("worst_bound").number(samples[worst].error_bound);
    w.key("worst_at");
    put(w, work.mesh.points[worst]);
  }
  gpu_json(w, work.eval->gpu());
  w.end_object();
  return pack.take(w.take());
}
```
<!-- context:end -->

## Connections
- [[dot-add()_16]] - `calls` [INFERRED]
- [[dot-result()_3]] - `calls` [EXTRACTED]
- [[dot-take()_5]] - `calls` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Sample_11]] - `references` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[add_samples()]] - `calls` [EXTRACTED]
- [[gpu_json()]] - `calls` [EXTRACTED]
- [[put()_1]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[singles()]] - `calls` [EXTRACTED]
- [[span_12]] - `references` [EXTRACTED]
- [[string_71]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171