---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 386"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_386
---

# Occupancy

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::Occupancy` · in [[direct.h]] · [include/fieldgeom/view/direct.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:47)

```cpp
// The coarse grid a ray walks through. A cell that is not full holds no point of the surface.
struct Occupancy {
  double side = 0.0;  // of a coarse cell, mm
  Cell first;         // the coarse cell at the corner of the grid
  std::uint32_t nx = 0;
  std::uint32_t ny = 0;
  std::uint32_t nz = 0;
  std::vector<std::uint8_t> full;  // nx * ny * nz, x fastest
  std::uint64_t cells = 0;         // of them full
  bool any_open = false;           // a cell where the field has no bound is in it

  bool at(std::int32_t i, std::int32_t j, std::int32_t k) const {
    const std::int64_t a = std::int64_t{i} - first.i;
    const std::int64_t b = std::int64_t{j} - first.j;
    const std::int64_t c = std::int64_t{k} - first.k;
    if (a < 0 || b < 0 || c < 0 || a >= nx || b >= ny || c >= nz) return false;
    return full[static_cast<std::size_t>((c * ny + b) * nx + a)] != 0;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-at()_7]] - `method` [EXTRACTED]
- [[Cell_11]] - `references` [EXTRACTED]
- [[Direct]] - `references` [EXTRACTED]
- [[DirectJobImpl]] - `references` [EXTRACTED]
- [[DirectJoboccupancy()]] - `references` [EXTRACTED]
- [[DirectRequest]] - `references` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[any_open]] - `defines` [EXTRACTED]
- [[cells_7]] - `defines` [EXTRACTED]
- [[direct.h]] - `contains` [EXTRACTED]
- [[first_14]] - `defines` [EXTRACTED]
- [[full_1]] - `defines` [EXTRACTED]
- [[next_run()]] - `references` [EXTRACTED]
- [[nx_1]] - `defines` [EXTRACTED]
- [[ny_1]] - `defines` [EXTRACTED]
- [[nz]] - `defines` [EXTRACTED]
- [[side_19]] - `defines` [EXTRACTED]
- [[uint32_t_88]] - `references` [EXTRACTED]
- [[uint64_t_47]] - `references` [EXTRACTED]
- [[uint8_t_18]] - `references` [EXTRACTED]
- [[vector_113]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_386