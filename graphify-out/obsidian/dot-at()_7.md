---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 386"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_386
---

# .at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::Occupancy::at` · in [[direct.h]] · [include/fieldgeom/view/direct.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:57)

```cpp
  bool at(std::int32_t i, std::int32_t j, std::int32_t k) const {
    const std::int64_t a = std::int64_t{i} - first.i;
    const std::int64_t b = std::int64_t{j} - first.j;
    const std::int64_t c = std::int64_t{k} - first.k;
    if (a < 0 || b < 0 || c < 0 || a >= nx || b >= ny || c >= nz) return false;
    return full[static_cast<std::size_t>((c * ny + b) * nx + a)] != 0;
  }
```
<!-- context:end -->

## Connections
- [[Occupancy]] - `method` [EXTRACTED]
- [[int32_t_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_386