---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L358"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# vote()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:358](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:358)

```cpp
// Is the foot point inside the face? The boundary point nearest to it tells: between the two lies
// no other piece of the boundary, so the foot is on the side of the edge that it is seen from.
// (The same argument as side_by_nearest() in face_set_build.cpp. On each of the five surfaces the
// points within a given straight distance of a point are in one piece.) Pieces that are equally
// near within the arithmetic must agree. Where they do not, the foot is either so close to the
// boundary that both answers give the same distance (kBeside), or the point is redone.
FG_HD int vote(std::uint32_t head, const float* v, V3 p, const FootF& f, float allow) {
  const float tau = v[0] + v[1] * f.stretch;
  const V3 q = (p - f.off * f.n) - v3(v + 2);
  float in = kFar;
  float out = kFar;
  float best = kFar;
  V3 way{0.0F, 0.0F, 0.0F};
  v += 5;
  for (std::uint32_t i = head >> 16; i > 0; --i) {
    const std::uint32_t h = word(v);
    const Near n = nearby(h, v + 1, q);
    if (!(n.w < -tau)) {
      in = smaller(in, n.dist);
    }
    if (!(n.w > tau)) {
      out = smaller(out, n.dist);
    }
    if (n.dist < best) {
      best = n.dist;
      way = (h & 15U) == kRedo ? V3{kFar, 0.0F, 0.0F} : n.y;
    }
    v += 1 + size_of(h);
  }
  if (in + 2.0F * tau < out) {
    return kIn;
  }
  if (out + 2.0F * tau < in) {
    return kOut;
  }
  // From p to that boundary point, against the way to the foot.
  return norm(f.off * f.n + way) - size(f.off) <= allow ? kBeside : kUnsure;
}
```
<!-- context:end -->

## Connections
- [[dot-word()_1]] - `calls` [INFERRED]
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[FootF]] - `references` [EXTRACTED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[evaluate()_4]] - `calls` [EXTRACTED]
- [[nearby()]] - `calls` [EXTRACTED]
- [[norm()_4]] - `calls` [EXTRACTED]
- [[size()]] - `calls` [EXTRACTED]
- [[size_of()_1]] - `calls` [EXTRACTED]
- [[smaller()]] - `calls` [EXTRACTED]
- [[uint32_t_75]] - `references` [EXTRACTED]
- [[v3()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86