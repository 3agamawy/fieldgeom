---
source_file: "include/fieldgeom/eval/budget.h"
type: "code"
community: "Community 263"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# Budgeted

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Budgeted` · in [[budget.h]] · [include/fieldgeom/eval/budget.h:52](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/budget.h:52)

```cpp
struct Budgeted {
  std::vector<Sample> samples;    // by point. Status Unknown where the point was not done
  std::vector<Origin> origin;     // by point: who answered it
  std::vector<Missing> missing;   // by point: why it has no answer, or Nothing
  std::uint64_t needed = 0;       // bytes the fast evaluator would take for all points at once
  std::uint64_t tile_points = 0;  // the points of one tile. 0: the fast evaluator was not used
  std::uint64_t tiles = 0;        // tiles the fast evaluator answered
  std::uint64_t peak = 0;         // bytes of the largest of them
  std::uint64_t fast = 0;         // points by origin
  std::uint64_t reference = 0;
  std::uint64_t not_done = 0;
  // Why the reference answered points, when it did: no fast evaluator, no memory for one point,
  // or a fault. Empty when the fast evaluator answered every point it was asked.
  std::string why_reference;
  std::vector<std::string> faults;  // each fault that was caught, in words
  double seconds = 0.0;
};
```
<!-- context:end -->

## Connections
- [[Missing]] - `references` [EXTRACTED]
- [[Origin]] - `references` [EXTRACTED]
- [[Sample_28]] - `references` [EXTRACTED]
- [[budget.h]] - `contains` [EXTRACTED]
- [[evaluate_within()]] - `references` [EXTRACTED]
- [[fast]] - `defines` [EXTRACTED]
- [[faults]] - `defines` [EXTRACTED]
- [[missing_3]] - `defines` [EXTRACTED]
- [[needed]] - `defines` [EXTRACTED]
- [[not_done]] - `defines` [EXTRACTED]
- [[origin_3]] - `defines` [EXTRACTED]
- [[peak]] - `defines` [EXTRACTED]
- [[reference_2]] - `defines` [EXTRACTED]
- [[samples_4]] - `defines` [EXTRACTED]
- [[seconds_2]] - `defines` [EXTRACTED]
- [[string_72]] - `references` [EXTRACTED]
- [[tile_points]] - `defines` [EXTRACTED]
- [[tiles]] - `defines` [EXTRACTED]
- [[uint64_t_25]] - `references` [EXTRACTED]
- [[vector_90]] - `references` [EXTRACTED]
- [[why_reference]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263