---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L277"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# Motion

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:277](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:277)

```cpp
struct Motion {
  std::vector<brick::Ball> body;
  std::vector<brick::Pose> poses;
  std::size_t runs = 0;
};
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[body_2]] - `defines` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[motion_of()]] - `references` [EXTRACTED]
- [[poses_1]] - `defines` [EXTRACTED]
- [[runs_2]] - `defines` [EXTRACTED]
- [[size_t_27]] - `references` [EXTRACTED]
- [[vector_67]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48