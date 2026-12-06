---
source_file: "src/graph/shape.cpp"
type: "code"
community: "Community 18"
location: "L380"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_18
---

# to_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:380](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:380)

```cpp
std::string to_json(const Shape& shape) {
  const Graph& g = shape.graph;
  JsonWriter j;
  j.begin_object();
  j.key("fieldgeom_shape").count(kShapeVersion);
  j.key("units").text("mm");
  j.key("root").count(shape.root.v);
  const std::uint64_t node_after = g.nodes().empty() ? 1 : g.nodes().back().id.v + 1;
  const std::uint64_t param_after = g.params().empty() ? 1 : g.params().back().id.v + 1;
  if (g.next_node_id() != node_after || g.next_param_id() != param_after) {
    j.key("next_ids").begin_array(true);
    j.count(g.next_node_id()).count(g.next_param_id());
    j.end_array();
  }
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
      j.key("args").begin_array();
      for (const Scalar& s : n.args) {
        if (const double* number = std::get_if<double>(&s)) {
          j.exact(*number);
        } else {
          j.begin_object();
          j.key("param").count(std::get<ParamId>(s).v);
          j.end_object();
        }
      }
      j.end_array();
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
  j.end_object();
  return j.take();
}
```
<!-- context:end -->

## Connections
- [[dot-nodes()]] - `calls` [INFERRED]
- [[dot-params()]] - `calls` [INFERRED]
- [[Graph]] - `references` [INFERRED]
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - `rationale_for` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Shape_8]] - `references` [EXTRACTED]
- [[hex_of()]] - `calls` [EXTRACTED]
- [[kind_name()]] - `calls` [INFERRED]
- [[shape.cpp]] - `contains` [EXTRACTED]
- [[string_24]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_18