---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# grow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:154](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:154)

```cpp
// Builds the hierarchy over order[first .. first+count), halving at the longest side of each box.
// `box` gives the box of an item. Returns the position of the node made.
template <class BoxOf>
std::uint32_t grow(std::vector<Node>& nodes, std::vector<std::uint32_t>& order, std::uint32_t first,
                   std::uint32_t count, const BoxOf& box) {
  Node node;
  node.box = box(order[first]);
  for (std::uint32_t i = 1; i < count; ++i) {
    node.box = hull(node.box, box(order[first + i]));
  }
  const auto index = static_cast<std::uint32_t>(nodes.size());
  nodes.push_back(node);
  if (count <= 2) {
    nodes[index].first = first;
    nodes[index].count = count;
    return index;
  }
  const Vec3 size = node.box.hi - node.box.lo;
  const int axis = size.x >= size.y && size.x >= size.z ? 0 : (size.y >= size.z ? 1 : 2);
  const auto middle = [&](std::uint32_t item) {
    const Box3& b = box(item);
    return axis == 0 ? b.lo.x + b.hi.x : (axis == 1 ? b.lo.y + b.hi.y : b.lo.z + b.hi.z);
  };
  std::sort(order.begin() + first, order.begin() + first + count,
            [&](std::uint32_t a, std::uint32_t b) {
              const double ma = middle(a);
              const double mb = middle(b);
              return ma != mb ? ma < mb : a < b;
            });
  const std::uint32_t half = count / 2;
  const std::uint32_t left = grow(nodes, order, first, half, box);
  const std::uint32_t right = grow(nodes, order, first + half, count - half, box);
  nodes[index].child[0] = left;
  nodes[index].child[1] = right;
  return index;
}
```
<!-- context:end -->

## Connections
- [[dot-hierarchies()]] - `calls` [EXTRACTED]
- [[Node_4]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[grow()]] - `calls` [EXTRACTED]
- [[hull()]] - `calls` [INFERRED]
- [[uint32_t_17]] - `references` [EXTRACTED]
- [[vector_27]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151