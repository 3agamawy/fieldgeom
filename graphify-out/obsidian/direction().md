---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 22"
location: "L91"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_22
---

# direction()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:91](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:91)

```cpp
// The unit vector along v, for every v in the box: v / |v|. Returns false, leaving `out` alone,
// when the box may contain the zero vector or is not finite, because then there is no direction.
// The box is scaled by a power of two first, so tiny and huge vectors lose nothing.
inline bool direction(const IVec3& v, IVec3& out) {
  const double big = std::max({std::fabs(v.x.lo()), std::fabs(v.x.hi()), std::fabs(v.y.lo()),
                               std::fabs(v.y.hi()), std::fabs(v.z.lo()), std::fabs(v.z.hi())});
  if (!(big > 0.0) || !std::isfinite(big)) {
    return false;
  }
  const IVec3 w = Interval(std::ldexp(1.0, -std::ilogb(big))) * v;
  const Interval len = norm(w);
  if (!(len.lo() > 0.0)) {
    return false;
  }
  out = {w.x / len, w.y / len, w.z / len};
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[aim()]] - `calls` [INFERRED]
- [[capsule_foot()]] - `calls` [INFERRED]
- [[eval()]] - `calls` [INFERRED]
- [[in_ruled()]] - `calls` [INFERRED]
- [[in_sphere()]] - `calls` [INFERRED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[leaf_eval()]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [EXTRACTED]
- [[normal_at()]] - `calls` [INFERRED]
- [[plane_foot()]] - `calls` [INFERRED]
- [[prepare_torus_rings()]] - `calls` [INFERRED]
- [[radial()]] - `calls` [INFERRED]
- [[sphere_foot()]] - `calls` [INFERRED]
- [[torus_along_ring()]] - `calls` [INFERRED]
- [[torus_foot()]] - `calls` [INFERRED]
- [[torus_to_ring()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_22