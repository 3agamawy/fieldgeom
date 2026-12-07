---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 211"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# Tally

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:34)

```cpp
struct Tally {
  std::size_t points = 0;
  std::size_t redone = 0;
  std::size_t unknown = 0;
  std::size_t wrong = 0;
  double used = 0.0;         // the largest part of a stated bound that was needed
  double worst_error = 0.0;  // the largest difference from the reference, in mm
  double worst_bound = 0.0;  // the largest bound stated, in mm
};
```
<!-- context:end -->

## Connections
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[compare()]] - `references` [EXTRACTED]
- [[points_6]] - `defines` [EXTRACTED]
- [[redone]] - `defines` [EXTRACTED]
- [[report()]] - `references` [EXTRACTED]
- [[size_t_18]] - `references` [EXTRACTED]
- [[unknown_5]] - `defines` [EXTRACTED]
- [[used_1]] - `defines` [EXTRACTED]
- [[worst_bound]] - `defines` [EXTRACTED]
- [[worst_error]] - `defines` [EXTRACTED]
- [[wrong]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211