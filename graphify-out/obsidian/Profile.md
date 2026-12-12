---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 177"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_177
---

# Profile

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:47)

```cpp
struct Profile {
  std::vector<Vec3> corners;
  std::vector<Side> sides;
  // The pieces of the plane it bounds. Each is a list of closed chains of sides.
  std::vector<std::vector<std::vector<std::uint32_t>>> regions;
  std::function<bool(double, double)> inside;
};
```
<!-- context:end -->

## Connections
- [[Side_3]] - `references` [EXTRACTED]
- [[Touching]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[arc_frame()]] - `references` [EXTRACTED]
- [[corners_4]] - `defines` [EXTRACTED]
- [[draw_out()]] - `references` [EXTRACTED]
- [[drawn_out()]] - `references` [EXTRACTED]
- [[function_2]] - `references` [EXTRACTED]
- [[in_plane()_1]] - `references` [EXTRACTED]
- [[inside_2]] - `defines` [EXTRACTED]
- [[regions]] - `defines` [EXTRACTED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]
- [[sides]] - `defines` [EXTRACTED]
- [[sweep_of()]] - `references` [EXTRACTED]
- [[uint32_t_29]] - `references` [EXTRACTED]
- [[vector_41]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_177