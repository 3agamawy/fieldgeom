---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# Found

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:126](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:126)

```cpp
struct Found {
  std::size_t points = 0;
  std::size_t outside = 0;    // mark 66: the GPU's answer is not within its bound of the reference
  std::size_t unlike = 0;     // mark 67: not the answer of the origin
  std::size_t other = 0;      // another face is named, and is equally near
  std::size_t not_there = 0;  // another face is named, and is not there
  std::size_t mixed = 0;      // an occurrence that is not the same one throughout
  std::size_t left[2] = {0, 0};     // points the GPU left to the processor, at the origin and far
  double widest[4] = {0, 0, 0, 0};  // reference at the origin and far, GPU at the origin and far
  bool gpu = false;
  std::string why;
};
```
<!-- context:end -->

## Connections
- [[compare()_3]] - `references` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `contains` [EXTRACTED]
- [[gpu_2]] - `defines` [EXTRACTED]
- [[left_5]] - `defines` [EXTRACTED]
- [[mixed_1]] - `defines` [EXTRACTED]
- [[not_there_1]] - `defines` [EXTRACTED]
- [[other_6]] - `defines` [EXTRACTED]
- [[outside_5]] - `defines` [EXTRACTED]
- [[points_33]] - `defines` [EXTRACTED]
- [[size_t_62]] - `references` [EXTRACTED]
- [[string_134]] - `references` [EXTRACTED]
- [[unlike_1]] - `defines` [EXTRACTED]
- [[why_12]] - `defines` [EXTRACTED]
- [[widest_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67