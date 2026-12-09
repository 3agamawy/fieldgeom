---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 267"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_267
---

# Tally

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:35)

```cpp
struct Tally {
  std::size_t points = 0;
  std::size_t redone = 0;
  std::size_t unknown = 0;
  std::size_t wrong = 0;
  std::size_t in_gaps = 0;   // off by more than the bound, and by no more than the file's gaps
  double used = 0.0;         // the largest part of a stated bound that was needed
  double worst_error = 0.0;  // the largest difference from the reference, in mm
  double worst_bound = 0.0;  // the largest bound stated, in mm
};
```
<!-- context:end -->

## Connections
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[compare()]] - `references` [EXTRACTED]
- [[in_gaps]] - `defines` [EXTRACTED]
- [[points_10]] - `defines` [EXTRACTED]
- [[redone]] - `defines` [EXTRACTED]
- [[report()_1]] - `references` [EXTRACTED]
- [[size_t_41]] - `references` [EXTRACTED]
- [[unknown_3]] - `defines` [EXTRACTED]
- [[used_2]] - `defines` [EXTRACTED]
- [[worst_bound]] - `defines` [EXTRACTED]
- [[worst_error]] - `defines` [EXTRACTED]
- [[wrong_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_267