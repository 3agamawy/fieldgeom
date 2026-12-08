---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L345"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# Standing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:345](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:345)

```cpp
// The solids of a group, on the processor.
struct Standing {
  std::vector<std::shared_ptr<const Bricks>> bricks;  // one for each file
  std::vector<brick::Placed> placed;
  std::vector<fg::brep::Stand> stands;
  std::vector<fg::gpu::Place> places;
  std::vector<Vec3> points;  // near the solids, and near where they meet
  double slack = 0.0;
};
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[Place_9]] - `references` [EXTRACTED]
- [[Placed_8]] - `references` [EXTRACTED]
- [[Stand]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_2]] - `defines` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[placed_9]] - `defines` [EXTRACTED]
- [[places_1]] - `defines` [EXTRACTED]
- [[points_8]] - `defines` [EXTRACTED]
- [[shared_ptr_20]] - `references` [EXTRACTED]
- [[slack_4]] - `defines` [EXTRACTED]
- [[stand()]] - `references` [EXTRACTED]
- [[stands]] - `defines` [EXTRACTED]
- [[vector_61]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48