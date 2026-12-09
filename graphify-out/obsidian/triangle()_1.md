---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 46"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_46
---

# triangle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:97](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:97)

```cpp
Triangle triangle(const Surface& s, std::size_t t) {
  return {s.points[s.triangles[3 * t]], s.points[s.triangles[3 * t + 1]],
          s.points[s.triangles[3 * t + 2]]};
}
```
<!-- context:end -->

## Connections
- [[Surface_17]] - `references` [EXTRACTED]
- [[TEST()_23]] - `calls` [EXTRACTED]
- [[Triangle]] - `references` [EXTRACTED]
- [[farthest_drawn_point()]] - `calls` [EXTRACTED]
- [[farthest_true_point()]] - `calls` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_41]] - `references` [EXTRACTED]
- [[volume()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_46