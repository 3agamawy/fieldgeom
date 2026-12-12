---
source_file: "apps/fg/view_slices.cpp"
type: "code"
community: "Community 144"
location: "L206"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_144
---

# view_slices_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_slices.cpp]] · [apps/fg/view_slices.cpp:206](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:206)

```cpp
std::string view_slices_json(const api::Scene& scene, const Slices& slices,
                             const mesh::Surface* surface) {
  PatchTable table;
  JsonWriter j;
  j.begin_object();
  j.key("note").text(slices.note);
  if (scene.import.file.format == "fieldgeom shape" && scene.program != nullptr) {
    const graph::Fingerprint print = graph::fingerprint(scene.graph, scene.root);
    j.key("fingerprint").begin_object();
    j.key("code").text(print.code);
    j.key("complete").flag(print.complete);
    j.key("missing").text(print.missing);
    j.key("formula").text(print.formula);
    j.key("place").text(print.place);
    j.end_object();
  }
  // What the field cannot answer, as building it found.
  j.key("diagnostics").begin_array();
  Diagnostics found = scene.diagnostics;
  scene.no_faces(found);
  for (const Diagnostic& d : found.items()) {
    j.begin_object();
    j.key("severity").text(to_string(d.severity));
    j.key("code").text(d.code);
    j.key("id").count(d.entity_id);
    j.key("message").text(d.message);
    j.key("effect").text(d.effect);
    j.end_object();
  }
  j.end_array();
  j.key("list").begin_array();
  for (const Slice& s : slices.list) {
    if (s.samples.size() != std::size_t{s.request.nx} * s.request.ny) continue;
    std::vector<unsigned char> value;
    std::vector<unsigned char> bound;
    std::vector<unsigned char> patch;
    std::vector<unsigned char> status;
    for (const eval::Sample& sample : s.samples) {
      put_f64(value, sample.value);
      put_f32_up(bound, sample.error_bound);
      put(patch, table.index(sample.patch));
      status.push_back(static_cast<unsigned char>(sample.status));
    }
    j.begin_object();
    j.key("axis").text(std::string(1, s.axis));
    j.key("at").number(s.at);
    j.key("origin");
    vector(j, s.request.plane.origin);
    j.key("u");
    vector(j, s.request.plane.x);
    j.key("v");
    vector(j, s.request.plane.y);
    j.key("width").number(s.request.width);
    j.key("height").number(s.request.height);
    j.key("nx").count(s.request.nx);
    j.key("ny").count(s.request.ny);
    j.key("value").text(base64(value));
    j.key("bound").text(base64(bound));
    j.key("patch").text(base64(patch));
    j.key("status").text(base64(status));
    j.end_object();
  }
  j.end_array();

  // The drawn surface. Its faces are numbered in the same table as those of the slices, so that a
  // face has one colour in both.
  j.key("surface");
  if (surface == nullptr) {
    j.null();
  } else {
    std::vector<unsigned char> point;
    std::vector<unsigned char> normal;
    std::vector<unsigned char> patch;
    std::vector<unsigned char> triangle;
    for (std::size_t i = 0; i < surface->points.size(); ++i) {
      const Vec3& p = surface->points[i];
      const Vec3& n = surface->normals[i];
      for (const double v : {p.x, p.y, p.z}) put_f32(point, v);
      // Four signed bytes, the last one empty: enough for light and shadow.
      for (const double v : {n.x, n.y, n.z, 0.0}) {
```
*… 29 more lines: [apps/fg/view_slices.cpp:206-314](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:206)*
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[dot-list()_3]] - `calls` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[PatchTable]] - `references` [INFERRED]
- [[Scene_7]] - `references` [EXTRACTED]
- [[Scene]] - `references` [INFERRED]
- [[Slices]] - `references` [EXTRACTED]
- [[Surface_7]] - `references` [EXTRACTED]
- [[base64()]] - `calls` [EXTRACTED]
- [[patch_json()]] - `calls` [EXTRACTED]
- [[put()]] - `calls` [EXTRACTED]
- [[put_f32()]] - `calls` [EXTRACTED]
- [[put_f32_up()]] - `calls` [EXTRACTED]
- [[put_f64()]] - `calls` [EXTRACTED]
- [[string_23]] - `references` [EXTRACTED]
- [[to_string()_4]] - `calls` [INFERRED]
- [[vector()_1]] - `calls` [EXTRACTED]
- [[view()]] - `calls` [INFERRED]
- [[view_slices.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_144