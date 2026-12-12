---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 402"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_402
---

# ExportOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::ExportOptions` · in [[export.h]] · [include/fieldgeom/mesh/export.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:38)

```cpp
struct ExportOptions {
  double cell = 0.0;       // the side of a cell, mm. 0: the longest side of the shape's box / 96
  double within_mm = 0.0;  // above 0: the field may be asked with this allowance (the GPU)
  std::uint64_t most = 4'000'000;  // cells. A grid that would hold more is not made
};
```
<!-- context:end -->

## Connections
- [[cell_13]] - `defines` [EXTRACTED]
- [[export.h]] - `contains` [EXTRACTED]
- [[export_mesh()]] - `references` [EXTRACTED]
- [[most_4]] - `defines` [EXTRACTED]
- [[uint64_t_52]] - `references` [EXTRACTED]
- [[within_mm_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_402