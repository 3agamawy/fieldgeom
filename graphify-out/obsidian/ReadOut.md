---
source_file: "include/fieldgeom/scan/compare.h"
type: "code"
community: "Community 395"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_395
---

# ReadOut

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::scan::ReadOut` · in [[compare.h]] · [include/fieldgeom/scan/compare.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/scan/compare.h:30)

```cpp
struct ReadOut {
  std::uint64_t samples = 0;

  // Certified: value - error_bound <= deviation <= value + error_bound.
  std::uint64_t certified = 0;
  std::size_t worst = kNone;  // the certified sample of the largest size, kNone when there is none
  double most_out = 0.0;      // the largest certified deviation outside the part (0: none)
  double most_in = 0.0;       // the largest inside, a negative number (0: none)
  double mean_size = 0.0;     // the mean of the sizes of the certified deviations
  double widest_bound = 0.0;  // the widest error bound among the certified

  // Bound-only: the point is at least abs(value) - error_bound from the part.
  std::uint64_t bound_only = 0;
  std::size_t farthest = kNone;  // the bound-only sample with the largest such lower bound
  double at_least = 0.0;         // that lower bound, mm (0: none, or none above 0)

  std::uint64_t unknown = 0;
};
```
<!-- context:end -->

## Connections
- [[ScanReport]] - `references` [EXTRACTED]
- [[at_least]] - `defines` [EXTRACTED]
- [[bound_only_6]] - `defines` [EXTRACTED]
- [[certified_3]] - `defines` [EXTRACTED]
- [[compare.h]] - `contains` [EXTRACTED]
- [[farthest_1]] - `defines` [EXTRACTED]
- [[mean_size]] - `defines` [EXTRACTED]
- [[most_in]] - `defines` [EXTRACTED]
- [[most_out]] - `defines` [EXTRACTED]
- [[read_out()]] - `references` [EXTRACTED]
- [[samples_7]] - `defines` [EXTRACTED]
- [[size_t_53]] - `references` [EXTRACTED]
- [[uint64_t_47]] - `references` [EXTRACTED]
- [[unknown_6]] - `defines` [EXTRACTED]
- [[widest_bound]] - `defines` [EXTRACTED]
- [[worst_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_395