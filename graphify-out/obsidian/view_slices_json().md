---
source_file: "apps/fg/view_slices.cpp"
type: "code"
community: "Community 272"
location: "L150"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_272
---

# view_slices_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_slices.cpp]] · [apps/fg/view_slices.cpp:150](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:150)

```cpp
std::string view_slices_json(const api::Scene& scene, const Slices& slices,
                             const mesh::Surface* surface) {
  // Every surface a sample names, once. Entry 0 stands for "none".
  using Key = std::tuple<std::uint64_t, std::uint32_t, std::uint32_t>;
  std::map<Key, std::uint32_t> index;
  std::vector<eval::PatchId> patches;
  const auto index_of = [&](const eval::PatchId& p) {
    const auto [it, fresh] = index.try_emplace(Key{p.node, p.face, p.instance}, 0U);
    if (fresh) {
      patches.push_back(p);
      it->second = static_cast<std::uint32_t>(patches.size());
    }
    return it->second;
  };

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
      put(patch, index_of(sample.patch));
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
```
*… 87 more lines: [apps/fg/view_slices.cpp:150-316](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:150)*
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[Graph]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Scene_19]] - `references` [EXTRACTED]
- [[Scene]] - `references` [INFERRED]
- [[Slices]] - `references` [EXTRACTED]
- [[Surface_13]] - `references` [EXTRACTED]
- [[base64()]] - `calls` [EXTRACTED]
- [[put()_1]] - `calls` [EXTRACTED]
- [[put_f32()]] - `calls` [EXTRACTED]
- [[put_f32_up()]] - `calls` [EXTRACTED]
- [[put_f64()]] - `calls` [EXTRACTED]
- [[string_53]] - `references` [EXTRACTED]
- [[to_string()_3]] - `calls` [INFERRED]
- [[vector()_1]] - `calls` [EXTRACTED]
- [[view()]] - `calls` [INFERRED]
- [[view_slices.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_272