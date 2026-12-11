---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# Tally

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[solid_leaf_test.cpp]] · [tests/solid_leaf_test.cpp:88](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:88)

```cpp
struct Tally {
  int points = 0;
  int certified = 0;
  int twin_certified = 0;
  int failures = 0;
  double widest = 0.0;
};
```
<!-- context:end -->

## Connections
- [[certified_2]] - `defines` [EXTRACTED]
- [[compare()_2]] - `references` [EXTRACTED]
- [[failures]] - `defines` [EXTRACTED]
- [[points_14]] - `defines` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]
- [[twin_certified]] - `defines` [EXTRACTED]
- [[widest_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts