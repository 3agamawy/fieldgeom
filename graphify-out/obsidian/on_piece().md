---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 28"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# on_piece()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.h]] · [include/fieldgeom/view/witness.h:74](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:74)

```cpp
// True when `x`, a point in the plane of the witness's disc, is on its piece: within the
// footprint of the point and on its side of every end. Whoever draws a witness draws this.
inline bool on_piece(const Witness& w, const Vec3& x) {
  const Vec3 off = x - w.point;
  if (dot(off, off) > w.footprint * w.footprint) return false;
  for (std::uint8_t n = 0; n < w.ended; ++n) {
    if (dot(off, w.ends[n].along) > w.ends[n].at) return false;
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[Witness]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[witness.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28