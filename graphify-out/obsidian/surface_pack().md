---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L196"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# surface_pack()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:196](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:196)

```cpp
std::string surface_pack(const mesh::Surface& s, const api::GpuUse& use, Model& model) {
  Pack pack;
  std::vector<std::int8_t> normals;
  for (const Vec3& n : s.normals) {
    // Four bytes each, the last one empty: enough for light and shadow.
    for (const double v : {n.x, n.y, n.z, 0.0}) {
      normals.push_back(static_cast<std::int8_t>(std::lround(127.0 * v)));
    }
  }
  std::vector<std::uint32_t> patch;
  {
    const std::lock_guard<std::mutex> lock(model.mutex);
    for (const std::uint32_t p : s.patch) patch.push_back(model.table.index(s.patches[p]));
  }
  pack.add<float>("points", "f32", singles(s.points));
  pack.add<std::int8_t>("normals", "i8", normals);
  pack.add<std::uint32_t>("patch", "u32", patch);
  pack.add<std::uint32_t>("triangles", "u32", s.triangles);
  JsonWriter w;
  w.begin_object();
  w.key("note").text(s.note);
  w.key("tolerance").number(s.tolerance);
  w.key("smallest_cell").number(s.smallest_cell);
  w.key("probed").count(s.probed);
  w.key("farthest").number(s.farthest);
  w.key("no_bound").count(s.no_bound);
  w.key("open").count(s.open);
  w.key("suspect").count(s.suspect);
  w.key("limited").flag(s.limited);
  gpu_json(w, use);
  // Where the drawing's time went, seconds.
  const mesh::SurfaceTimes& t = s.times;
  w.key("times").begin_object(true);
  w.key("rounds").count(static_cast<std::uint64_t>(t.rounds));
  for (const auto& [name, v] :
       {std::pair{"grow", t.grow}, std::pair{"crossings", t.crossings},
        std::pair{"corners", t.corners}, std::pair{"triangles", t.triangles},
        std::pair{"check", t.check}, std::pair{"write", t.write}, std::pair{"field", t.field}}) {
    w.key(name).number(v);
  }
  w.end_object();
  w.end_object();
  return pack.take(w.take());
}
```
<!-- context:end -->

## Connections
- [[dot-add()_17]] - `calls` [INFERRED]
- [[dot-picture()_2]] - `calls` [EXTRACTED]
- [[dot-result()_3]] - `calls` [EXTRACTED]
- [[dot-take()_6]] - `calls` [INFERRED]
- [[GpuUse_4]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Surface_8]] - `references` [EXTRACTED]
- [[gpu_json()]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[singles()]] - `calls` [EXTRACTED]
- [[string_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171