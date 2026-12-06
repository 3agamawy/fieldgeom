---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L442"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# coverage()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:442](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:442)

```cpp
Coverage coverage(const graph::Shape& shape, const compile::Program& program) {
  // Who names a face, and who owns a node: the first feature in each case.
  std::map<FaceOrigin, graph::Owner> named;
  std::map<std::uint64_t, graph::FeatureId> owned;
  for (const Feature& f : shape.features.list) {
    for (const FaceName& n : f.faces) {
      named.emplace(n.origin, graph::Owner{f.id, n.role, n.number});
    }
  }
  for (const Feature& f : shape.features.list) {
    for (const NodeId maker : f.makers) {
      for (const std::uint64_t under : nodes_under(shape.graph, maker)) {
        owned.emplace(under, f.id);
      }
    }
  }
  // Every leaf once, whatever the number of its placements, in the order of the node ids.
  std::map<std::uint64_t, const compile::Leaf*> sources;
  for (const compile::Leaf& leaf : program.leaves) {
    sources.emplace(leaf.source.v, &leaf);
  }
  Coverage out;
  for (const auto& [node, leaf] : sources) {
    const std::uint32_t count = face_count(program, *leaf);
    for (std::uint32_t face = 0; face < count; ++face) {
      if (!face_exists(*leaf, face)) {
        continue;
      }
      const FaceOrigin origin{NodeId{node}, face};
      if (const auto by_name = named.find(origin); by_name != named.end()) {
        out.in_features.push_back({origin, by_name->second});
      } else if (const auto by_node = owned.find(node); by_node != owned.end()) {
        out.in_features.push_back({origin, graph::Owner{by_node->second, {}, 0}});
      } else {
        out.unrecognised.push_back({origin, {}});
      }
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[Shape_12]] - `references` [EXTRACTED]
- [[face_count()_1]] - `calls` [EXTRACTED]
- [[face_exists()]] - `calls` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[nodes_under()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds