---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L289"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# map_pack()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:289](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:289)

```cpp
std::string map_pack(const Work& work, std::span<const eval::Sample> samples) {
  const io::TriangleMesh& mesh = work.scan->mesh();
  Pack pack;
  pack.add<float>("points", "f32", singles(mesh.points));
  pack.add<std::uint32_t>("triangles", "u32", mesh.triangles);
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
    put(w, mesh.points[worst]);
  }
  gpu_json(w, work.scan->gpu());
  // The read-out by status, and how much of each face of the part the scan shows
  // (docs/specs/PHASE_1_5.md, #9): the engine's own answer, as `fg` and Python give it.
  w.key("scan");
  api::write_json(work.scan->report(), w);
  // The faces of that list as the page numbers them, in the same order.
  w.key("scan_faces").begin_array(true);
  {
    const std::lock_guard<std::mutex> lock(work.model->mutex);
    for (const scan::FaceCover& f : work.scan->report().coverage.faces) {
      w.count(work.model->table.index(f.face));
    }
  }
  w.end_array();
  w.key("made_on").count(work.made_on);
  w.end_object();
  return pack.take(w.take());
}
```
<!-- context:end -->

## Connections
- [[dot-add()_21]] - `calls` [INFERRED]
- [[dot-result()_3]] - `calls` [EXTRACTED]
- [[dot-take()_7]] - `calls` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Sample_14]] - `references` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[add_samples()]] - `calls` [EXTRACTED]
- [[gpu_json()]] - `calls` [EXTRACTED]
- [[put()_1]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[singles()]] - `calls` [EXTRACTED]
- [[span_11]] - `references` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171