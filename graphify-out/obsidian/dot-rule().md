---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 79"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_79
---

# .rule()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph.cpp]] · [src/graph/graph.cpp:126](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:126)

```cpp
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
```
<!-- context:end -->

## Connections
- [[dot-input()]] - `calls` [EXTRACTED]
- [[dot-of()]] - `calls` [EXTRACTED]
- [[dot-offset()_1]] - `calls` [EXTRACTED]
- [[dot-swapped()]] - `calls` [EXTRACTED]
- [[dot-union_of()]] - `calls` [EXTRACTED]
- [[Classifier]] - `method` [EXTRACTED]
- [[DistanceClass]] - `references` [EXTRACTED]
- [[Node_4]] - `references` [EXTRACTED]
- [[is_boolean()]] - `calls` [EXTRACTED]
- [[no_promise()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_79