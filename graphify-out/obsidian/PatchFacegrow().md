---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L688"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# PatchFace::grow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::grow` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:688](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:688)

```cpp
// The hierarchy over the leaves, halving at the longest side of each box. The leaves are put in
// its order.
void PatchFace::grow(std::uint32_t first, std::uint32_t count) {
  if (nodes_.empty()) {
    const auto size = static_cast<std::size_t>(surface_.size());
    for (Leaf& l : leaves_) {
      l.box = box_of(&points_[l.first], size, 2.0 * surface_.error);
    }
  }
  Node node;
  node.box = leaves_[first].box;
  for (std::uint32_t i = 1; i < count; ++i) {
    node.box = hull(node.box, leaves_[first + i].box);
  }
  const std::size_t index = nodes_.size();
  node.first = first;
  node.count = count;
  nodes_.push_back(node);
  if (count <= 2) {
    return;
  }
  const Vec3 size = node.box.hi - node.box.lo;
  const int axis = size.x >= size.y && size.x >= size.z ? 0 : (size.y >= size.z ? 1 : 2);
  const auto middle = [&](const Leaf& l) {
    return axis == 0 ? l.box.lo.x + l.box.hi.x
                     : (axis == 1 ? l.box.lo.y + l.box.hi.y : l.box.lo.z + l.box.hi.z);
  };
  const auto from = leaves_.begin() + first;
  std::sort(from, from + count, [&](const Leaf& a, const Leaf& b) {
    const double ma = middle(a);
    const double mb = middle(b);
    return ma != mb ? ma < mb : a.first < b.first;
  });
  const std::uint32_t half = count / 2;
  nodes_[index].child[0] = static_cast<std::uint32_t>(nodes_.size());
  grow(first, half);
  nodes_[index].child[1] = static_cast<std::uint32_t>(nodes_.size());
  grow(first + half, count - half);
}
```
<!-- context:end -->

## Connections
- [[dot-grow()]] - `calls` [EXTRACTED]
- [[dot-size()_2]] - `calls` [INFERRED]
- [[PatchFace]] - `method` [EXTRACTED]
- [[box_of()]] - `calls` [EXTRACTED]
- [[patch_trim.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155