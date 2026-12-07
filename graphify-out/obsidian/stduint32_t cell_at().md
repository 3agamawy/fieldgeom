---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L518"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# std::uint32_t cell_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::std::uint32_t cell_at` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:518](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:518)

```cpp
FG_HD std::uint32_t cell_at(const View& view, double px, double py, double pz) {
  const double fx = (px - view.x) * view.scale;
  const double fy = (py - view.y) * view.scale;
  const double fz = (pz - view.z) * view.scale;
  const double top = static_cast<double>(1U << kLevels);
  if (!(fx >= 0.0 && fy >= 0.0 && fz >= 0.0 && fx < top && fy < top && fz < top)) {
    return kNoCell;
  }
  const std::uint32_t ix = static_cast<std::uint32_t>(fx);
  const std::uint32_t iy = static_cast<std::uint32_t>(fy);
  const std::uint32_t iz = static_cast<std::uint32_t>(fz);
  int shift = kLevels - view.grid_level;
  std::uint32_t at =
      view.grid[(((iz >> shift) << view.grid_level | (iy >> shift)) << view.grid_level) |
                (ix >> shift)];
  while ((at & kLeafBit) == 0U) {
    --shift;
    at = view.nodes[at +
                    (((iz >> shift) & 1U) << 2 | ((iy >> shift) & 1U) << 1 | ((ix >> shift) & 1U))];
  }
  return at & ~kLeafBit;
}
```
<!-- context:end -->

## Connections
- [[FG_HD]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86