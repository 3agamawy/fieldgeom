---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L135"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# gpu

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:135](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:135)

```cpp
  std::size_t left[2] = {0, 0};     // points the GPU left to the processor, at the origin and far
  double widest[4] = {0, 0, 0, 0};  // reference at the origin and far, GPU at the origin and far
  bool gpu = false;
```
<!-- context:end -->

## Connections
- [[Found_3]] - `defines` [EXTRACTED]
- [[TEST()_45]] - `calls` [EXTRACTED]
- [[compare()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67