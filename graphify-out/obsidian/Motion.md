---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L407"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# Motion

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:407](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:407)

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
- [[body_7]] - `defines` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[motion_of()]] - `references` [EXTRACTED]
- [[poses_4]] - `defines` [EXTRACTED]
- [[runs_4]] - `defines` [EXTRACTED]
- [[size_t_59]] - `references` [EXTRACTED]
- [[vector_139]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48