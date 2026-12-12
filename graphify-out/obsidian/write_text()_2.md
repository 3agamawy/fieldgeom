---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L138"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# write_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:138](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:138)

```cpp
void write_text(const Report& r, std::string& out) {
  const graph::Graph& g = r.shape.graph;
  const graph::Features& all = r.shape.features;
  out += r.scene.import.file.name + ": " + count_of(all.list.size(), "feature") + ", " +
         count_of(all.datums.size(), "datum") + ", " + count_of(g.params().size(), "parameter") +
         "\n";
  for (const std::string& edit : r.edits) out += edit + "\n";
  if (!g.params().empty()) out += "parameters\n";
  for (const graph::Param& p : g.params()) {
    out += "  #" + std::to_string(p.id.v) + " \"" + p.name + "\" = " + text_of(p.value) + "\n";
  }
  if (!all.list.empty()) out += "features\n";
  for (std::size_t i = 0; i < all.list.size(); ++i) {
    const graph::Feature& f = all.list[i];
    const feature::Status& s = r.states[i];
    out += "  " + feature_text(all, f.id) + ", " + f.kind + ": " +
           std::string(feature::state_name(s.state)) + "\n";
    if (s.state != feature::State::Ok) {
      out += label("what") + s.what + "\n";
      out += label("where") + s.where + "\n";
      out += label("remedy") + s.remedy + "\n";
    }
    if (!f.note.empty()) out += label("note") + f.note + "\n";
    for (const feature::FaceCheck& c : s.faces) {
      out += label(c.name.role + (c.name.number == 1 ? "" : " " + std::to_string(c.name.number))) +
             face_text(g, c.name.origin) + ": " + finding(c) + "\n";
    }
    for (const graph::FaceRef& ref : f.inputs) {
      const graph::Resolved found = graph::resolve(all, g, ref);
      out += "      placed on " + std::string(ref.number == 0 ? "every " : "") + "\"" + ref.role +
             "\"" + (ref.number > 1 ? " " + std::to_string(ref.number) : "") + " of " +
             feature_text(all, ref.feature) + ": " +
             (found.how == graph::Found::ByName ? "found " : "") +
             std::string(graph::found_name(found.how)) + "\n";
    }
    for (const graph::Relation& rel : f.relations) {
      out += "      " + spaced(graph::relation_name(rel.kind)) + " " + feature_text(all, rel.to) +
             "\n";
    }
  }
  if (!all.datums.empty()) out += "datums\n";
  for (const graph::Datum& d : all.datums) {
    out += "  #" + std::to_string(d.id.v) + (d.name.empty() ? "" : " \"" + d.name + "\"") + ", " +
           std::string(graph::datum_name(d.kind)) + ":";
    for (const graph::Scalar& s : d.args) out += " " + text_of(g.value(s));
    out += "\n";
  }
  if (r.counted) {
    const std::size_t in = r.coverage.in_features.size();
    const std::size_t not_in = r.coverage.unrecognised.size();
    out += "surfaces: " + std::to_string(in + not_in) + ", " + std::to_string(in) +
           " in a feature, " + std::to_string(not_in) + " unrecognised\n";
    // The unrecognised ones by node, in the order of the nodes.
    std::map<std::uint64_t, std::vector<std::uint32_t>> by_node;
    for (const auto& f : r.coverage.unrecognised) by_node[f.face.node.v].push_back(f.face.face);
    for (const auto& [node, faces] : by_node) {
      out += "  unrecognised: " + count_of(faces.size(), "face") + " of " +
             node_text(g, graph::NodeId{node});
      if (faces.size() <= 12) {
        out += " (";
        for (std::size_t k = 0; k < faces.size(); ++k) {
          out += (k == 0 ? "" : " ") + std::to_string(faces[k]);
        }
        out += ")";
      }
      out += "\n";
    }
  } else {
    out += "surfaces: not counted, the shape has no field\n";
  }
  if (r.document != nullptr && !r.document->design()) write_round(*r.document, out);
  const graph::ReferenceCount& n = r.references;
  out += "references: " + std::to_string(n.total()) + ", " + std::to_string(n.by_name) +
         " by name, " + std::to_string(n.waiting) + " waiting, " + std::to_string(n.missing) +
         " missing, " + std::to_string(n.not_found) + " not found\n";
}
```
<!-- context:end -->

## Connections
- [[dot-params()]] - `calls` [INFERRED]
- [[dot-total()_1]] - `calls` [INFERRED]
- [[Graph]] - `references` [INFERRED]
- [[Report]] - `references` [EXTRACTED]
- [[count_of()]] - `calls` [EXTRACTED]
- [[face_text()_1]] - `calls` [EXTRACTED]
- [[feature_text()]] - `calls` [EXTRACTED]
- [[features()]] - `calls` [EXTRACTED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[finding()]] - `calls` [EXTRACTED]
- [[label()_1]] - `calls` [EXTRACTED]
- [[node_text()_1]] - `calls` [EXTRACTED]
- [[spaced()]] - `calls` [EXTRACTED]
- [[string_119]] - `references` [EXTRACTED]
- [[text_of()_5]] - `calls` [EXTRACTED]
- [[write_round()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53