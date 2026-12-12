---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 149"
location: "L349"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_149
---

# Graph::validate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::validate` · in [[graph.cpp]] · [src/graph/graph.cpp:349](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:349)

```cpp
std::vector<Diagnostic> Graph::validate(NodeId root) const {
  std::vector<Diagnostic> out;
  const Node* top = find(root);
  if (top == nullptr) {
    Diagnostic d;
    d.severity = Severity::Error;
    d.code = "graph.missing_node";
    d.entity_id = root.v;
    d.message = "node #" + std::to_string(root.v) + " does not exist";
    d.effect = "There is no shape to build.";
    out.push_back(std::move(d));
    return out;
  }
  if (top->suppressed) {
    out.push_back(
        error(*top, "graph.suppressed", describe(*top) + " is suppressed",
              "Nothing is left of the shape. Unsuppress it, or build from another node."));
  }

  // Depth first, each node once. 1: being visited (an input that leads back here is a cycle),
  // 2: done.
  Classifier classes(*this);
  std::map<std::uint64_t, int> state;
  struct Visit {
    const Node* node;
    std::size_t next = 0;
  };
  std::vector<Visit> stack{{top}};
  state[root.v] = 1;
  while (!stack.empty()) {
    Visit& v = stack.back();
    const Node& n = *v.node;
    if (v.next == 0) {
      std::vector<Diagnostic> own = check_node(*this, n);
      out.insert(out.end(), own.begin(), own.end());
    }
    if (v.next < n.inputs.size()) {
      const std::size_t i = v.next++;
      const Node* child = find(n.inputs[i]);
      if (child == nullptr) {
        out.push_back(
            error(n, "graph.missing_node",
                  describe(n) + ": its input #" + std::to_string(n.inputs[i].v) + " does not exist",
                  "The shape cannot be built."));
        continue;
      }
      if (child->suppressed) {
        // A Boolean does without a suppressed input, except the one a difference starts from.
        const bool needed = !is_boolean(n.kind) || (n.kind == Kind::Difference && i == 0) ||
                            active_inputs(n).empty();
        if (needed) {
          out.push_back(error(n, "graph.suppressed",
                              describe(n) + ": its input " + describe(*child) + " is suppressed",
                              "Nothing is left for this node to work on. Unsuppress the input, "
                              "or suppress this node too."));
        }
        continue;
      }
      int& s = state[child->id.v];
      if (s == 1) {
        out.push_back(
            error(n, "graph.cycle",
                  describe(n) + ": its input " + describe(*child) + " leads back to itself",
                  "The shape cannot be built."));
      } else if (s == 0) {
        s = 1;
        stack.push_back({child});
      }
      continue;
    }
    // All inputs seen: the rules that need to know what the input promises.
    if (n.kind == Kind::Offset && check_node(*this, n).empty()) {
      const Node* child = find(n.inputs[0]);
      const double r = value(n.args[0]);
      if (child != nullptr && !child->suppressed && r != 0.0) {
        const DistanceClass c = classes.of(child->id);
        const DistanceKind moved = r > 0.0 ? c.outside : c.inside;
        if (!c.complete) {
          out.push_back(error(n, "graph.incomplete_input",
                              describe(n) + ": part of the surface of its input " +
```
*… 19 more lines: [src/graph/graph.cpp:349-447](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:349)*
<!-- context:end -->

## Connections
- [[dot-active_inputs()]] - `calls` [EXTRACTED]
- [[dot-find()_2]] - `calls` [EXTRACTED]
- [[dot-value()]] - `calls` [EXTRACTED]
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Graph]] - `method` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[check_node()]] - `calls` [EXTRACTED]
- [[describe()]] - `calls` [EXTRACTED]
- [[error()]] - `calls` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[is_boolean()]] - `calls` [EXTRACTED]
- [[to_string()_4]] - `calls` [INFERRED]
- [[vector_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_149