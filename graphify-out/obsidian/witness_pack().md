---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L397"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# witness_pack()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:397](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:397)

```cpp
// The points of plan B: where, the normal, the face, how near the surface is, and how sure.
std::string witness_pack(const Work& work) {
  const std::shared_ptr<const view::WitnessCache> cache = work.witness->cache();
  Pack pack;
  std::vector<Vec3> points;
  std::vector<std::int8_t> normals;
  std::vector<std::uint32_t> patch;
  std::vector<float> bound;
  std::vector<float> footprint;
  std::vector<std::uint8_t> status;
  // The ends of each piece, two to a point: which way (four numbers each, the last one nothing)
  // and how far. An end that does not count is all zeros.
  std::vector<std::int8_t> ends;
  std::vector<float> ends_at;
  std::uint64_t ended = 0;
  std::uint64_t by_status[3] = {0, 0, 0};
  {
    const std::lock_guard<std::mutex> lock(work.model->mutex);
    for (const view::Witness& p : cache->points) {
      points.push_back(p.point);
      for (const double c : {p.normal.x, p.normal.y, p.normal.z, 0.0}) {
        normals.push_back(static_cast<std::int8_t>(std::lround(127.0 * c)));
      }
      patch.push_back(work.model->table.index(p.patch));
      bound.push_back(up(p.bound));
      footprint.push_back(up(p.footprint));
      status.push_back(static_cast<std::uint8_t>(p.status));
      ++by_status[static_cast<std::size_t>(p.status)];
      ended += p.ended > 0;
      for (std::uint8_t n = 0; n < 2; ++n) {
        const view::End e = n < p.ended ? p.ends[n] : view::End{};
        for (const double c : {e.along.x, e.along.y, e.along.z, 0.0}) {
          ends.push_back(static_cast<std::int8_t>(std::lround(127.0 * c)));
        }
        ends_at.push_back(static_cast<float>(e.at));
      }
    }
  }
  pack.add<float>("points", "f32", singles(points));
  pack.add<std::int8_t>("normals", "i8", normals);
  pack.add<std::uint32_t>("patch", "u32", patch);
  pack.add<float>("bound", "f32", bound);
  pack.add<float>("footprint", "f32", footprint);
  pack.add<std::uint8_t>("status", "u8", status);
  pack.add<std::int8_t>("ends", "i8", ends);
  pack.add<float>("ends_at", "f32", ends_at);
  const view::Refilled& did = work.witness->refilled();
  JsonWriter w;
  w.begin_object();
  w.key("path").text(api::to_string(api::SurfacePath::Witnesses));
  w.key("note").text(cache->note);
  w.key("spacing").number(cache->cells.size);
  w.key("tolerance").number(cache->tolerance);
  w.key("cells").count(cache->cells.cells.size());
  w.key("open").count(cache->open.size());
  w.key("certified").count(by_status[0]);
  w.key("bound_only").count(by_status[1]);
  w.key("unknown").count(by_status[2]);
  w.key("ended").count(ended);  // points whose piece ends at an edge of its face
  w.key("asked").count(cache->asked);
  // What a refill after an edit did. refilled false: the cache was made from nothing.
  w.key("refilled").flag(did.done);
  w.key("refilled_cells").count(did.cells);
  w.key("dropped").count(did.dropped);
  w.key("made").count(did.made);
  w.key("dirty").begin_array();
  for (const Box3& box : work.witness->dirty()) {
    w.begin_array(true);
    put(w, box.lo);
    put(w, box.hi);
    w.end_array();
  }
  w.end_array();
  w.key("seconds").number(work.witness->seconds());
  gpu_json(w, work.witness->gpu());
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
- [[Work]] - `references` [EXTRACTED]
- [[gpu_json()]] - `calls` [EXTRACTED]
- [[put()_1]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[singles()]] - `calls` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171