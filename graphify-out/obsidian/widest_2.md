---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L134"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# widest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:134](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:134)

```cpp
  std::size_t mixed = 0;      // an occurrence that is not the same one throughout
  std::size_t left[2] = {0, 0};     // points the GPU left to the processor, at the origin and far
  double widest[4] = {0, 0, 0, 0};  // reference at the origin and far, GPU at the origin and far
```
<!-- context:end -->

## Connections
- [[Found_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67