---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 103"
location: "L432"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_103
---

# .grow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:432](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:432)

```cpp
  std::uint32_t grow(std::uint32_t first, std::uint32_t count) {
    Node node;
    node.box = d.faces[d.order[first]].box;
    for (std::uint32_t i = 1; i < count; ++i) {
      node.box = hull(node.box, d.faces[d.order[first + i]].box);
    }
    const auto index = static_cast<std::uint32_t>(d.nodes.size());
    d.nodes.push_back(node);
    if (count <= 2) {
      d.nodes[index].first = first;
      d.nodes[index].count = count;
      return index;
    }
    const Vec3 size = node.box.hi - node.box.lo;
    const int axis = size.x >= size.y && size.x >= size.z ? 0 : (size.y >= size.z ? 1 : 2);
    const auto middle = [&](std::uint32_t face) {
      const Box3& b = d.faces[face].box;
      return axis == 0 ? b.lo.x + b.hi.x : (axis == 1 ? b.lo.y + b.hi.y : b.lo.z + b.hi.z);
    };
    std::sort(d.order.begin() + first, d.order.begin() + first + count,
              [&](std::uint32_t a, std::uint32_t b) {
                const double ma = middle(a);
                const double mb = middle(b);
                return ma != mb ? ma < mb : a < b;
              });
    const std::uint32_t half = count / 2;
    const std::uint32_t left = grow(first, half);
    const std::uint32_t right = grow(first + half, count - half);
    d.nodes[index].child[0] = left;
    d.nodes[index].child[1] = right;
    return index;
  }
```
<!-- context:end -->

## Connections
- [[dot-grow()]] - `calls` [EXTRACTED]
- [[dot-run()_2]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[hull()]] - `calls` [INFERRED]
- [[uint32_t_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_103