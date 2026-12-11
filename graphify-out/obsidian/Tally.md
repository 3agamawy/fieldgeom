---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 301"
location: "L162"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_301
---

# Tally

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:162](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:162)

```cpp
struct Tally {
  std::size_t points = 0;
  std::size_t unlike = 0;      // another status, or a value outside the two bounds
  std::size_t other_side = 0;  // both are sure of the side, and it is not the same
  std::size_t other_face = 0;  // another face is named: it may be equally near
  std::size_t not_there = 0;   // and it is not: no point around the nearest one has it
  std::size_t wide = 0;        // the GPU's bound is wider than was allowed
  std::size_t left = 0;        // points the GPU left to the processor
  double widest = 0.0;
  double apart = 0.0;  // the largest difference between two values
};
```
<!-- context:end -->

## Connections
- [[apart]] - `defines` [EXTRACTED]
- [[compare()_1]] - `references` [EXTRACTED]
- [[expect_none()]] - `references` [EXTRACTED]
- [[left_3]] - `defines` [EXTRACTED]
- [[not_there]] - `defines` [EXTRACTED]
- [[other_face]] - `defines` [EXTRACTED]
- [[other_side]] - `defines` [EXTRACTED]
- [[points_13]] - `defines` [EXTRACTED]
- [[same_face_or_as_near()]] - `references` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_39]] - `references` [EXTRACTED]
- [[unlike]] - `defines` [EXTRACTED]
- [[wide_2]] - `defines` [EXTRACTED]
- [[widest]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_301