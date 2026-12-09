---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 196"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# Side

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:39)

```cpp
// One side of a profile in the xy plane, from corner to corner, with the solid on its left.
struct Side {
  std::uint32_t from = 0;
  std::uint32_t to = 0;
  double radius = 0.0;  // 0: straight
  Vec3 centre{};
  bool left = true;  // an arc turns left, around the solid, or right, around a hollow
};
```
<!-- context:end -->

## Connections
- [[Profile]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[arc_frame()]] - `references` [EXTRACTED]
- [[centre_1]] - `defines` [EXTRACTED]
- [[from_1]] - `defines` [EXTRACTED]
- [[left_1]] - `defines` [EXTRACTED]
- [[radius_3]] - `defines` [EXTRACTED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]
- [[sweep_of()]] - `references` [EXTRACTED]
- [[to_1]] - `defines` [EXTRACTED]
- [[uint32_t_41]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196