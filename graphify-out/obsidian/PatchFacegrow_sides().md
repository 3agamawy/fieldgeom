---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L727"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# PatchFace::grow_sides()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::grow_sides` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:727](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:727)

```cpp
// The same over the sides, in scaled parameters left as they are: the boxes are in (u, v).
void PatchFace::grow_sides(std::uint32_t first, std::uint32_t count) {
  Node2 node;
  for (const int k : {0, 1}) {
    node.lo[k] = kInf;
    node.hi[k] = -kInf;
    for (std::uint32_t i = 0; i < count; ++i) {
      const Side& e = sides_[side_order_[first + i]];
      node.lo[k] = std::min({node.lo[k], e.a[k], e.b[k]});
      node.hi[k] = std::max({node.hi[k], e.a[k], e.b[k]});
      node.band = std::max(node.band, e.band);
    }
  }
  const std::size_t index = side_nodes_.size();
  node.first = first;
  node.count = count;
  side_nodes_.push_back(node);
  if (count <= 4) {
    return;
  }
  const int axis =
      scale_[0] * (node.hi[0] - node.lo[0]) >= scale_[1] * (node.hi[1] - node.lo[1]) ? 0 : 1;
  const auto from = side_order_.begin() + first;
  std::sort(from, from + count, [&](std::uint32_t a, std::uint32_t b) {
    const double ma = sides_[a].a[axis] + sides_[a].b[axis];
    const double mb = sides_[b].a[axis] + sides_[b].b[axis];
    return ma != mb ? ma < mb : a < b;
  });
  const std::uint32_t half = count / 2;
  side_nodes_[index].child[0] = static_cast<std::uint32_t>(side_nodes_.size());
  grow_sides(first, half);
  side_nodes_[index].child[1] = static_cast<std::uint32_t>(side_nodes_.size());
  grow_sides(first + half, count - half);
}
```
<!-- context:end -->

## Connections
- [[dot-grow_sides()]] - `calls` [EXTRACTED]
- [[PatchFace]] - `method` [EXTRACTED]
- [[patch_trim.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155