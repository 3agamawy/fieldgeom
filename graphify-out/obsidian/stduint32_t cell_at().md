---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 170"
location: "L579"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_170
---

# std::uint32_t cell_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::std::uint32_t cell_at` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:579](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:579)

```cpp
FG_HD std::uint32_t cell_at(const View& view, double px, double py, double pz) {
  const double fx = (px - view.x) * view.scale;
  const double fy = (py - view.y) * view.scale;
  const double fz = (pz - view.z) * view.scale;
  const double top = static_cast<double>(1U << kLevels);
  if (!(fx >= 0.0 && fy >= 0.0 && fz >= 0.0 && fx < top && fy < top && fz < top)) {
    return kNoCell;
  }
  return cell_of(view, static_cast<std::uint32_t>(fx), static_cast<std::uint32_t>(fy),
                 static_cast<std::uint32_t>(fz));
}
```
<!-- context:end -->

## Connections
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_170