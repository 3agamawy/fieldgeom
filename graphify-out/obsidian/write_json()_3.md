---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L215"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# write_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:215](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:215)

```cpp
void write_json(const Report& r, std::string& out) {
  const graph::Graph& g = r.shape.graph;
  const graph::Features& all = r.shape.features;
  JsonWriter w;
  w.begin_object();
  w.key("file").text(r.scene.import.file.name);
  w.key("edits").begin_array();
  for (const std::string& edit : r.edits) w.text(edit);
  w.end_array();
  w.key("parameters").begin_array();
  for (const graph::Param& p : g.params()) {
    w.begin_object(true);
    w.key("id").count(p.id.v).key("name").text(p.name).key("value").number(p.value);
    w.end_object();
  }
  w.end_array();
  w.key("features").begin_array();
  for (std::size_t i = 0; i < all.list.size(); ++i) {
    const graph::Feature& f = all.list[i];
    const feature::Status& s = r.states[i];
    w.begin_object(true);
    w.key("id").count(f.id.v).key("name").text(f.name).key("kind").text(f.kind);
    w.key("state").text(joined(feature::state_name(s.state)));
    w.key("what").text(s.what).key("where").text(s.where).key("remedy").text(s.remedy);
    w.key("note").text(f.note).key("suppressed").flag(f.suppressed);
    w.key("makers").begin_array(true);
    for (const graph::NodeId maker : f.makers) w.count(maker.v);
    w.end_array();
    w.key("faces").begin_array(true);
    for (const feature::FaceCheck& c : s.faces) {
      w.begin_object(true);
      w.key("role").text(c.name.role).key("number").count(c.name.number);
      w.key("node").count(c.name.origin.node.v).key("face").count(c.name.origin.face);
      w.key("expect").text(expect_key(c.expect));
      w.key("resolved").flag(c.resolved).key("checked").flag(c.checked);
      w.key("samples").count(c.samples).key("shown").count(c.shown);
      w.key("covered").count(c.covered).key("bound_only").count(c.bound_only);
      w.key("sectors").count(c.sectors).key("sectors_shown").count(c.sectors_shown);
      w.end_object();
    }
    w.end_array();
    w.key("inputs").begin_array(true);
    for (const graph::FaceRef& ref : f.inputs) {
      w.begin_object(true);
      w.key("feature").count(ref.feature.v).key("role").text(ref.role);
      w.key("number").count(ref.number);
      w.key("found").text(joined(graph::found_name(graph::resolve(all, g, ref).how)));
      w.end_object();
    }
    w.end_array();
    w.key("relations").begin_array(true);
    for (const graph::Relation& rel : f.relations) {
      w.begin_object(true);
      w.key("kind").text(graph::relation_name(rel.kind)).key("to").count(rel.to.v);
      w.end_object();
    }
    w.end_array();
    w.end_object();
  }
  w.end_array();
  w.key("datums").begin_array();
  for (const graph::Datum& d : all.datums) {
    w.begin_object(true);
    w.key("id").count(d.id.v).key("name").text(d.name).key("kind").text(graph::datum_name(d.kind));
    w.key("values").begin_array(true);
    for (const graph::Scalar& s : d.args) w.number(g.value(s));
    w.end_array();
    w.end_object();
  }
  w.end_array();
  if (r.counted) {
    w.key("surfaces").begin_object(true);
    w.key("total").count(r.coverage.in_features.size() + r.coverage.unrecognised.size());
    w.key("in_features").count(r.coverage.in_features.size());
    w.key("unrecognised").begin_array(true);
    for (const auto& f : r.coverage.unrecognised) {
      w.begin_object(true);
      w.key("node").count(f.face.node.v).key("face").count(f.face.face);
      w.end_object();
    }
```
*… 16 more lines: [apps/fg/features.cpp:215-310](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:215)*
<!-- context:end -->

## Connections
- [[dot-params()]] - `calls` [INFERRED]
- [[Graph]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Report]] - `references` [EXTRACTED]
- [[expect_key()]] - `calls` [EXTRACTED]
- [[features()]] - `calls` [EXTRACTED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[features_json()]] - `calls` [EXTRACTED]
- [[joined()]] - `calls` [EXTRACTED]
- [[string_127]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53