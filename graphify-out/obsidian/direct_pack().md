---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L337"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# direct_pack()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:337](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:337)

```cpp
// A picture of plan A: for every pixel how far along its ray the surface is, how sure that is,
// the normal there and the face.
std::string direct_pack(const Work& work) {
  const view::DirectView& v = work.direct->view();
  Pack pack;
  std::vector<std::uint8_t> hit;
  std::vector<float> t;
  std::vector<float> within;
  std::vector<std::int8_t> normals;
  std::vector<std::uint32_t> patch;
  hit.reserve(v.hit.size());
  for (std::size_t i = 0; i < v.hit.size(); ++i) {
    hit.push_back(static_cast<std::uint8_t>(v.hit[i]));
    t.push_back(static_cast<float>(v.t[i]));
    within.push_back(up(v.within[i]));
    for (const double c : {v.normal[i].x, v.normal[i].y, v.normal[i].z, 0.0}) {
      normals.push_back(static_cast<std::int8_t>(std::lround(127.0 * c)));
    }
  }
  {
    const std::lock_guard<std::mutex> lock(work.model->mutex);
    for (const std::uint32_t p : v.patch) {
      patch.push_back(p == view::kNoPatch ? 0U : work.model->table.index(v.patches[p]));
    }
  }
  // 0 none, 1 certified, 2 not proven, 3 open, 4 on the cut
  pack.add<std::uint8_t>("hit", "u8", hit);
  pack.add<float>("t", "f32", t);
  pack.add<float>("within", "f32", within);
  pack.add<std::int8_t>("normals", "i8", normals);
  pack.add<std::uint32_t>("patch", "u32", patch);  // 0: none
  std::uint64_t by_kind[5] = {0, 0, 0, 0, 0};
  for (const view::Hit h : v.hit) ++by_kind[static_cast<std::size_t>(h)];
  JsonWriter w;
  w.begin_object();
  w.key("path").text(api::to_string(api::SurfacePath::Direct));
  w.key("note").text(v.note);
  w.key("width").count(v.width);
  w.key("rows").count(v.rows);
  w.key("tolerance").number(v.tolerance);
  w.key("none").count(by_kind[0]);
  w.key("certified").count(by_kind[1]);
  w.key("not_proven").count(by_kind[2]);
  w.key("open").count(by_kind[3]);
  w.key("on_cut").count(by_kind[4]);
  w.key("away").count(v.away);
  w.key("skipped").count(v.skipped);
  w.key("cleared").count(v.cleared);
  w.key("by_spans").count(v.by_spans);
  w.key("by_steps").count(v.by_steps);
  w.key("asked").count(v.asked);
  w.key("rounds").count(v.rounds);
  w.key("spans_used").flag(v.spans_used);
  w.key("seconds_cells").number(work.direct->seconds_cells());
  w.key("seconds_rays").number(work.direct->seconds_rays());
  gpu_json(w, work.direct->gpu());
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
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171