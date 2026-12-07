---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 184"
location: "L248"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# Motion

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:248](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:248)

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
- [[size_t_13]] - `references` [EXTRACTED]
- [[vector_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184