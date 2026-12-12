---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 138"
location: "L96"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_138
---

# WitnessCache

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::WitnessCache` · in [[witness.h]] · [include/fieldgeom/view/witness.h:96](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:96)

```cpp
struct WitnessCache {
  SurfaceCells cells;
  std::vector<Witness> points;  // in the order of their cells
  std::vector<Cell> open;       // cells without a witness, sorted
  double tolerance = 0.0;       // the one that was used
  std::uint64_t asked = 0;      // points the field was asked about, the cells' included
  std::string note;             // no cache: why
};
```
<!-- context:end -->

## Connections
- [[dot-compare()]] - `references` [EXTRACTED]
- [[Cell_3]] - `references` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Points_1]] - `references` [EXTRACTED]
- [[ScanJobImpl]] - `references` [EXTRACTED]
- [[ScanJobpoints()]] - `references` [EXTRACTED]
- [[ScanRequest]] - `references` [EXTRACTED]
- [[SurfaceCells]] - `references` [EXTRACTED]
- [[Witness]] - `references` [EXTRACTED]
- [[WitnessJobImpl]] - `references` [EXTRACTED]
- [[WitnessJobcache()]] - `references` [EXTRACTED]
- [[WitnessRequest]] - `references` [EXTRACTED]
- [[asked_1]] - `defines` [EXTRACTED]
- [[by_cell()]] - `references` [EXTRACTED]
- [[bytes_of()_1]] - `references` [EXTRACTED]
- [[cells_1]] - `defines` [EXTRACTED]
- [[drawn()]] - `references` [EXTRACTED]
- [[judge_ends()]] - `references` [EXTRACTED]
- [[note_1]] - `defines` [EXTRACTED]
- [[open_4]] - `defines` [EXTRACTED]
- [[points_9]] - `defines` [EXTRACTED]
- [[refill()_1]] - `references` [EXTRACTED]
- [[scan_report()]] - `references` [EXTRACTED]
- [[string_22]] - `references` [EXTRACTED]
- [[tolerance_1]] - `defines` [EXTRACTED]
- [[uint64_t_49]] - `references` [EXTRACTED]
- [[vector_25]] - `references` [EXTRACTED]
- [[witness.h]] - `contains` [EXTRACTED]
- [[witnesses()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_138