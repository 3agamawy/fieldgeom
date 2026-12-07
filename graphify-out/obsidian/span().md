---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L352"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# span()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:352](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:352)

```cpp
template <class R>
FG_HD int span(const CurveT<R>& k, const P<R>& c, R X) {
  if ((k.flags & kLoose) != 0U || (k.kind != kLine && k.kind != kCircle)) {
    return kSome;
  }
  const R far = X + k.err;
  const std::uint32_t arc = k.flags & kArcMask;
  if (k.kind == kCircle && arc == 0U) {
    return kWhole;
  }
  const R a = k.kind == kLine ? dot(c - k.o, k.z) : dot(c - k.v0, k.n0);
  const R b = k.kind == kLine ? k.len - a : dot(c - k.v1, k.n1);
  if (k.kind == kLine || arc == kArcMinor) {
    return a < -far || b < -far ? kNone : (a > far && b > far ? kWhole : kSome);
  }
  if (arc == kArcHalf) {
    return a < -far ? kNone : (a > far ? kWhole : kSome);
  }
  return a < -far && b < -far ? kNone : (a > far || b > far ? kWhole : kSome);
}
```
<!-- context:end -->

## Connections
- [[dot-use_stays()]] - `calls` [INFERRED]
- [[dot-vote_stays()]] - `calls` [INFERRED]
- [[CurveT]] - `references` [EXTRACTED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[beaten()]] - `calls` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[curve()_1]] - `calls` [EXTRACTED]
- [[dot()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11