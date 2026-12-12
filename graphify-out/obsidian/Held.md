---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 173"
location: "L115"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# Held

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:115](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:115)

```cpp
struct Held {
  std::uint64_t points = 0;
  std::uint64_t outside_bound = 0;   // the true distance is not in the stated interval
  std::uint64_t against_design = 0;  // the interval and that of the design have no value in common
  std::uint64_t certified = 0;
  std::uint64_t certified_wrong =
      0;  // labelled certified, and farther from the truth than its bound
  std::uint64_t bound_only = 0;
  std::uint64_t unknown = 0;
  double worst_certified = 0.0;
};
```
<!-- context:end -->

## Connections
- [[against_design]] - `defines` [EXTRACTED]
- [[bound_only_1]] - `defines` [EXTRACTED]
- [[certified_1]] - `defines` [EXTRACTED]
- [[certified_wrong]] - `defines` [EXTRACTED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]
- [[hold()]] - `references` [EXTRACTED]
- [[outside_bound]] - `defines` [EXTRACTED]
- [[points_11]] - `defines` [EXTRACTED]
- [[report()_2]] - `references` [EXTRACTED]
- [[uint64_t_18]] - `references` [EXTRACTED]
- [[unknown_3]] - `defines` [EXTRACTED]
- [[worst_certified]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173