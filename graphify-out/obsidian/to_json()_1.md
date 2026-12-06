---
source_file: "src/graph/shape.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L601"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Shell_Emission
---

# to_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:601](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:601)

```cpp
std::string to_json(const Shape& shape) {
  const Graph& g = shape.graph;
  JsonWriter j;
  j.begin_object();
  j.key("fieldgeom_shape").count(kShapeVersion);
  j.key("units").text("mm");
  j.key("root").count(shape.root.v);
  const Features& fs = shape.features;
  const std::uint64_t node_after = g.nodes().empty() ? 1 : g.nodes().back().id.v + 1;
  const std::uint64_t param_after = g.params().empty() ? 1 : g.params().back().id.v + 1;
  const std::uint64_t feature_after = fs.list.empty() ? 1 : fs.list.back().id.v + 1;
  const std::uint64_t datum_after = fs.datums.empty() ? 1 : fs.datums.back().id.v + 1;
  const bool records_ahead = fs.next_feature != feature_after || fs.next_datum != datum_after;
  if (g.next_node_id() != node_after || g.next_param_id() != param_after || records_ahead) {
    j.key("next_ids").begin_array(true);
    j.count(g.next_node_id()).count(g.next_param_id());
    if (records_ahead) {
      j.count(fs.next_feature).count(fs.next_datum);
    }
    j.end_array();
  }
  const auto scalars = [&](const std::vector<Scalar>& list) {
    j.begin_array();
    for (const Scalar& s : list) {
      if (const double* number = std::get_if<double>(&s)) {
        j.exact(*number);
      } else {
        j.begin_object();
        j.key("param").count(std::get<ParamId>(s).v);
        j.end_object();
      }
    }
    j.end_array();
  };
  j.key("params").begin_array();
  for (const Param& p : g.params()) {
    j.begin_object(true);
    j.key("id").count(p.id.v);
    j.key("name").text(p.name);
    j.key("value").exact(p.value);
    j.end_object();
  }
  j.end_array();
  j.key("nodes").begin_array();
  for (const Node& n : g.nodes()) {
    j.begin_object(true);
    j.key("id").count(n.id.v);
    j.key("kind").text(kind_name(n.kind));
    if (!n.name.empty()) {
      j.key("name").text(n.name);
    }
    if (!n.inputs.empty()) {
      j.key("inputs").begin_array();
      for (const NodeId input : n.inputs) {
        j.count(input.v);
      }
      j.end_array();
    }
    if (!n.args.empty()) {
      j.key("args");
      scalars(n.args);
    }
    if (!n.resources.empty()) {
      j.key("resources").begin_array();
      for (const ResourceId& r : n.resources) {
        j.text(hex_of(r));
      }
      j.end_array();
    }
    if (n.suppressed) {
      j.key("suppressed").flag(true);
    }
    j.end_object();
  }
  j.end_array();
  if (!fs.datums.empty()) {
    j.key("datums").begin_array();
    for (const Datum& d : fs.datums) {
      j.begin_object(true);
      j.key("id").count(d.id.v);
```
*… 76 more lines: [src/graph/shape.cpp:601-756](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:601)*
<!-- context:end -->

## Connections
- [[dot-next_node_id()]] - `calls` [INFERRED]
- [[dot-next_param_id()]] - `calls` [INFERRED]
- [[dot-nodes()]] - `calls` [INFERRED]
- [[dot-params()]] - `calls` [INFERRED]
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - `rationale_for` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Shape_10]] - `references` [EXTRACTED]
- [[datum_name()]] - `calls` [INFERRED]
- [[hex_of()]] - `calls` [EXTRACTED]
- [[kind_name()]] - `calls` [INFERRED]
- [[relation_name()]] - `calls` [INFERRED]
- [[shape.cpp]] - `contains` [EXTRACTED]
- [[string_33]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Fixture_Shell_Emission