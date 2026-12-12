---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# try_edges()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:87](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:87)

```cpp
// Brings `best` down to the distance of the face's nearest edge, if that is smaller.
void try_edges(const FaceSet::Data& d, Scratch& s, const PFace& f, const Vec3& p, double& best) {
  const auto one = [&](std::uint32_t edge) {
    if (box_distance(d.edges[edge].box, p) <= best) {
      best = std::min(best, near_of(d, s, edge, p).distance.hi());
    }
  };
  if (f.nodes.empty()) {
    for (const TrimUse& use : f.trim) {
      one(use.edge);
    }
    return;
  }
  s.edge_stack.assign(1, 0U);
  while (!s.edge_stack.empty()) {
    const Node& node = f.nodes[s.edge_stack.back()];
    s.edge_stack.pop_back();
    if (box_distance(node.box, p) > best) {
      continue;
    }
    if (node.child[0] == kNoIndex) {
      for (std::uint32_t i = 0; i < node.count; ++i) {
        one(f.trim[f.order[node.first + i]].edge);
      }
      continue;
    }
    const double left = box_distance(f.nodes[node.child[0]].box, p);
    const double right = box_distance(f.nodes[node.child[1]].box, p);
    s.edge_stack.push_back(node.child[left <= right ? 1 : 0]);
    s.edge_stack.push_back(node.child[left <= right ? 0 : 1]);
  }
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Scratch_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[box_distance()]] - `calls` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[hit_face()]] - `calls` [EXTRACTED]
- [[near_of()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17