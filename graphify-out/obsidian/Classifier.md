---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 79"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_79
---

# Classifier

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph.cpp]] · [src/graph/graph.cpp:110](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:110)

```cpp
class Classifier {
 public:
  explicit Classifier(const Graph& g) : g_(g) {}

  DistanceClass of(NodeId id) {
    if (const auto it = memo_.find(id.v); it != memo_.end()) {
      return it->second;
    }
    memo_[id.v] = no_promise();  // what a node sees if it is its own input
    const Node* n = g_.find(id);
    const DistanceClass c = (n == nullptr || !check_node(g_, *n).empty()) ? no_promise() : rule(*n);
    memo_[id.v] = c;
    return c;
  }

 private:
  DistanceClass rule(const Node& n) {
    const std::vector<NodeId> in = is_boolean(n.kind) ? g_.active_inputs(n) : n.inputs;
    switch (n.kind) {
      case Kind::Plane:
      case Kind::Sphere:
      case Kind::Box:
      case Kind::Cylinder:
      case Kind::Capsule:
      case Kind::Cone:
      case Kind::Torus:
        return {};
      case Kind::FaceSet:
        if (g_.value(n.args[0]) != 0.0) {
          return {};
        }
        return {DistanceKind::LowerBound, DistanceKind::LowerBound, 1.0, false};
      case Kind::Transform:
      case Kind::Scale:
        return input(n, 0);
      case Kind::Complement:
        return swapped(input(n, 0));
      case Kind::Union:
      case Kind::Intersection:
      case Kind::Difference: {
        if (in.empty() || (n.kind == Kind::Difference && in[0] != n.inputs[0])) {
          return no_promise();
        }
        // An intersection is the complement of the union of the complements, and A - B - C is
        // A intersected with the complements of B and C. A complement swaps the two sides.
        std::vector<DistanceClass> parts;
        for (std::size_t i = 0; i < in.size(); ++i) {
          const DistanceClass c = of(in[i]);
          const bool as_is = n.kind == Kind::Union || (n.kind == Kind::Difference && i > 0);
          parts.push_back(as_is ? c : swapped(c));
        }
        const DistanceClass u = union_of(parts);
        return n.kind == Kind::Union ? u : swapped(u);
      }
      case Kind::Offset:
        return offset(input(n, 0), g_.value(n.args[0]));
      case Kind::Sweep:
        // Outside, the least distance over the moves is the distance. Inside it is the depth in
        // the tool at one place, which the swept solid may exceed.
        return {DistanceKind::Exact, DistanceKind::LowerBound, 1.0, true};
      case Kind::Profile2D:
      case Kind::Revolve:
        break;
    }
    return no_promise();
  }

  DistanceClass input(const Node& n, std::size_t i) {
    const Node* child = g_.find(n.inputs[i]);
    return (child == nullptr || child->suppressed) ? no_promise() : of(n.inputs[i]);
  }
  static DistanceClass swapped(const DistanceClass& c) {
    return {c.inside, c.outside, c.lipschitz, c.complete};
  }
  // What a union (min) of fields with these classes promises. Outside, the smaller distance is
  // the distance. Inside, min only gives the deeper penetration, which is a lower bound at best.
  static DistanceClass union_of(const std::vector<DistanceClass>& parts) {
    DistanceClass out = parts[0];
    for (std::size_t i = 1; i < parts.size(); ++i) {
      out.outside = weaker(out.outside, parts[i].outside);
```
*… 25 more lines: [src/graph/graph.cpp:110-214](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:110)*
<!-- context:end -->

## Connections
- [[dot-Classifier()]] - `method` [EXTRACTED]
- [[dot-input()]] - `method` [EXTRACTED]
- [[dot-of()]] - `method` [EXTRACTED]
- [[dot-offset()_1]] - `method` [EXTRACTED]
- [[dot-rule()]] - `method` [EXTRACTED]
- [[dot-swapped()]] - `method` [EXTRACTED]
- [[dot-union_of()]] - `method` [EXTRACTED]
- [[DistanceClass]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[map_15]] - `references` [EXTRACTED]
- [[memo_]] - `defines` [EXTRACTED]
- [[uint64_t_75]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_79