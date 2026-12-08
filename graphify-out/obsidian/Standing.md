---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L343"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# Standing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:343](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:343)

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
- [[Place_10]] - `references` [EXTRACTED]
- [[Placed_7]] - `references` [EXTRACTED]
- [[Stand]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_3]] - `defines` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[placed_8]] - `defines` [EXTRACTED]
- [[places_1]] - `defines` [EXTRACTED]
- [[points_13]] - `defines` [EXTRACTED]
- [[shared_ptr_31]] - `references` [EXTRACTED]
- [[slack_7]] - `defines` [EXTRACTED]
- [[stand()]] - `references` [EXTRACTED]
- [[stands_1]] - `defines` [EXTRACTED]
- [[vector_78]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48