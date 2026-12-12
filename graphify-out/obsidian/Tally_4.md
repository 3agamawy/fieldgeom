---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# Tally

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:39)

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
- [[compare()_2]] - `references` [EXTRACTED]
- [[in_gaps]] - `defines` [EXTRACTED]
- [[points_31]] - `defines` [EXTRACTED]
- [[redone]] - `defines` [EXTRACTED]
- [[report()_2]] - `references` [EXTRACTED]
- [[size_t_59]] - `references` [EXTRACTED]
- [[unknown_8]] - `defines` [EXTRACTED]
- [[used_5]] - `defines` [EXTRACTED]
- [[worst_bound]] - `defines` [EXTRACTED]
- [[worst_error]] - `defines` [EXTRACTED]
- [[wrong_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48