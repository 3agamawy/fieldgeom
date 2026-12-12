---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 123"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# worst_error

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:46)

```cpp
  std::size_t in_gaps = 0;   // off by more than the bound, and by no more than the file's gaps
  double used = 0.0;         // the largest part of a stated bound that was needed
  double worst_error = 0.0;  // the largest difference from the reference, in mm
```
<!-- context:end -->

## Connections
- [[Tally_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123