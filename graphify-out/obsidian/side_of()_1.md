---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 301"
location: "L596"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_301
---

# side_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:596](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:596)

```cpp
// The side of a point that could not tell it: 1 outside, -1 inside, 0 not found. No surface is
// nearer than `at` says, so every point less far away is on the same side. The walk goes away from
// the nearest feature, always inside that ball, until it comes to a point that can tell. It keeps
// clear of the surface by more than the gaps of the file, through which it could slip. Outside the
// cube it is outside the solid.
FG_HD float side_of(const View& view, double px, double py, double pz, Answer at) {
  constexpr int kHops = 12;
  for (int hop = 0; hop < kHops; ++hop) {
    const float far = 0.9F * (at.value - at.bound) - 1.5F * view.slack;
    if (!(far > 0.0F)) {
      return 0.0F;
    }
    px += static_cast<double>(far * at.gx);
    py += static_cast<double>(far * at.gy);
    pz += static_cast<double>(far * at.gz);
    const std::uint32_t index = cell_at(view, px, py, pz);
    if (index == kNoCell) {
      return 1.0F;
    }
    const Cell& cell = view.cells[index];
    const V3 p{static_cast<float>(px - cell.x), static_cast<float>(py - cell.y),
               static_cast<float>(pz - cell.z)};
    at = evaluate(cell, view.words, p, view.allow, view.slack);
    if (at.state == kCertified) {
      return !(size(at.value) > at.bound + view.slack) ? 0.0F : (at.value > 0.0F ? 1.0F : -1.0F);
    }
  }
  return 0.0F;
}
```
<!-- context:end -->

## Connections
- [[Answer]] - `references` [EXTRACTED]
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[evaluate()_4]] - `calls` [EXTRACTED]
- [[lookup()]] - `calls` [INFERRED]
- [[score_solid()]] - `calls` [INFERRED]
- [[settle_side()]] - `calls` [EXTRACTED]
- [[size()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_301