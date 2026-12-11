---
source_file: "tests/field_apart_test.cpp"
type: "code"
community: "Community 105"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_105
---

# renumbered()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[field_apart_test.cpp]] · [tests/field_apart_test.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/tests/field_apart_test.cpp:65)

```cpp
// The same design with other ids. `spare` nodes and one parameter that nothing uses come first,
// so every id is larger. `turned`: the nodes are also made in another order, the last input of
// each first, so a node that had the smaller id of two can have the larger one.
Design renumbered(const Design& from, int spare, bool turned) {
  Design d;
  d.g.add_param("not used", 1.0);
  for (int i = 0; i < spare; ++i) d.g.add(fg::graph::Kind::Sphere, {}, {1.0 + i});
  std::map<std::uint64_t, ParamId> param;
  for (const fg::graph::Param& p : from.g.params()) param[p.id.v] = d.g.add_param(p.name, p.value);
  std::map<std::uint64_t, NodeId> made;
  const auto make = [&](const auto& self, NodeId id) -> NodeId {
    if (const auto at = made.find(id.v); at != made.end()) return at->second;
    const Node& n = *from.g.find(id);
    std::vector<NodeId> inputs(n.inputs.size());
    for (std::size_t k = 0; k < inputs.size(); ++k) {
      const std::size_t i = turned ? inputs.size() - 1 - k : k;
      inputs[i] = self(self, n.inputs[i]);
    }
    std::vector<Scalar> args = n.args;
    for (Scalar& s : args) {
      if (const ParamId* p = std::get_if<ParamId>(&s)) s = param.at(p->v);
    }
    Node node = n;
    node.id = d.g.add(n.kind, inputs, args, n.name);
    node.inputs = inputs;
    node.args = args;
    d.g = d.g.with_node(node);  // with what add() does not take: suppressed
    d.was[node.id.v] = from.was.at(id.v);
    return made[id.v] = node.id;
  };
  d.root = make(make, from.root);
  return d;
}
```
<!-- context:end -->

## Connections
- [[Design]] - `references` [EXTRACTED]
- [[TEST()_1]] - `calls` [EXTRACTED]
- [[field_apart_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_105