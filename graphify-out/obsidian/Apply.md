---
source_file: "src/graph/history.cpp"
type: "code"
community: "Community 279"
location: "L12"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# Apply

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[history.cpp]] · [src/graph/history.cpp:12](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/history.cpp:12)

```cpp
// Applies one command to the shape. What it returns is the reason it was refused, or nothing.
struct Apply {
  Shape& shape;

  std::string operator()(const SetParam& c) const {
    if (shape.graph.find_param(c.id) == nullptr) {
      return "there is no parameter #" + std::to_string(c.id.v);
    }
    if (!std::isfinite(c.value)) {
      return "the new value is not a finite number";
    }
    shape.graph = shape.graph.with_param(c.id, c.value);
    return {};
  }
  std::string operator()(const AddNode& c) const {
    Node n = c.node;
    n.id = shape.graph.add(n.kind, std::span<const NodeId>(n.inputs),
                           std::span<const Scalar>(n.args), n.name);
    shape.graph = shape.graph.with_node(n);  // the resources and the suppressed flag as well
    return {};
  }
  std::string operator()(const SetNode& c) const {
    if (shape.graph.find(c.node.id) == nullptr) {
      return "there is no node #" + std::to_string(c.node.id.v);
    }
    shape.graph = shape.graph.with_node(c.node);
    return {};
  }
  std::string operator()(const SetSuppressed& c) const {
    const Node* found = shape.graph.find(c.node);
    if (found == nullptr) {
      return "there is no node #" + std::to_string(c.node.v);
    }
    Node n = *found;
    n.suppressed = c.suppressed;
    shape.graph = shape.graph.with_node(n);
    return {};
  }
  std::string operator()(const RemoveNode& c) const {
    if (shape.graph.find(c.node) == nullptr) {
      return "there is no node #" + std::to_string(c.node.v);
    }
    if (c.node == shape.root) {
      return "node #" + std::to_string(c.node.v) + " is the shape itself: set another root first";
    }
    shape.graph = shape.graph.without_node(c.node);
    return {};
  }
  std::string operator()(const SetRoot& c) const {
    if (shape.graph.find(c.root) == nullptr) {
      return "there is no node #" + std::to_string(c.root.v);
    }
    shape.root = c.root;
    return {};
  }
  std::string operator()(const DeclareFeature& c) const {
    Feature f = c.feature;
    f.id = FeatureId{shape.features.next_feature++};
    shape.features.list.push_back(std::move(f));
    return {};
  }
  std::string operator()(const SetFeature& c) const {
    for (Feature& f : shape.features.list) {
      if (f.id == c.feature.id) {
        f = c.feature;
        return {};
      }
    }
    return "there is no feature #" + std::to_string(c.feature.id.v);
  }
  std::string operator()(const RemoveFeature& c) const {
    std::vector<Feature>& list = shape.features.list;
    const auto at =
        std::find_if(list.begin(), list.end(), [&](const Feature& f) { return f.id == c.id; });
    if (at == list.end()) {
      return "there is no feature #" + std::to_string(c.id.v);
    }
    list.erase(at);
    // A relation to it has nothing left to point at. A reference to one of its faces stays, and
    // is reported as not found by whoever resolves it.
```
*… 22 more lines: [src/graph/history.cpp:11-112](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/history.cpp:11)*
<!-- context:end -->

## Connections
- [[dot-operator()()_2]] - `method` [EXTRACTED]
- [[Shape_15]] - `references` [EXTRACTED]
- [[history.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279