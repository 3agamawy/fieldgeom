---
source_file: "include/fieldgeom/brep/brick_scene.h"
type: "code"
community: "Community 223"
location: "L96"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_223
---

# lookup()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_scene.h]] · [include/fieldgeom/brep/brick_scene.h:96](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_scene.h:96)

```cpp
// The answer at a point of the world. Answer::solid says whose face it is. kFine: with the second
// look of brick_fine.h.
template <bool kFine, bool kPatches = true>
FG_HD Answer lookup(const Placed* solids, std::uint32_t count, double px, double py, double pz) {
  Answer best;
  best.value = kFar;
  float slack = 0.0F;
  float known = kFar;  // of the other solids that gave an answer: none is nearer than this
  float other = kFar;  // and of those that gave none. Below 0: it may be anywhere
  // Why it is left, when it is: the reason of the first solid that left it in its own cube, else
  // kTogether once any solid had it in its cube.
  std::uint32_t why = kOutsideCube;
  for (std::uint32_t i = 0; i < count; ++i) {
    const Placed s = solids[i];  // a copy: the card keeps it at hand
    double q[3];
    into(s, px, py, pz, q);
    slack = larger(slack, s.view.slack);
    const float away = from_box(s, q);
    if (best.state == kCertified && away > size(best.value) + best.bound + 2.0F * slack) {
      other = smaller(other, away);
      continue;
    }
    Answer a = lookup<kPatches>(s.view, q[0], q[1], q[2]);
    if constexpr (kFine) {
      if (may_look_again(s.view, a)) {
        a = second_look<kPatches>(s.view, q[0], q[1], q[2]);
      }
    }
    a.solid = i;
    if (count == 1) {
      a.bound += a.state == kCertified ? s.more : 0.0F;
      turn_out(s, a.gx, a.gy, a.gz);
      return a;
    }
    if (a.state != kCertified) {
      if (why == kOutsideCube || why == kTogether) {
        why = a.state != kAskReference ? kTogether : (a.face != kOutsideCube ? a.face : why);
      }
      const bool outside =
          away > 0.0F || (a.value > 0.0F && cell_at(s.view, q[0], q[1], q[2]) != kNoCell &&
                          side_of<kPatches>(s.view, q[0], q[1], q[2], a) > 0.0F);
      other = smaller(other, outside ? larger(away, a.value - s.more) : -kFar);
      continue;
    }
    a.bound += s.more;
    turn_out(s, a.gx, a.gy, a.gz);
    why = why == kOutsideCube ? kTogether : why;
    if (best.state == kCertified) {
      const Answer& more = a.value < best.value ? best : a;
      known = smaller(known, more.value - more.bound);
    }
    if (best.state != kCertified || a.value < best.value) {
      best = a;
    }
  }
  if (best.state == kCertified) {
    const float least = best.value - best.bound;
    // Certainly outside. Where two solids touch, a point between them is nearly 0 from both and
    // deep inside the two together.
    const bool outside = least > slack && known > slack;
    if (outside && other >= least) {
      // Another solid is as near, and its answer has a larger bound.
      best.bound = known < least ? (best.value - known) * 1.000001F : best.bound;
      return best;
    }
    const float reach = size(best.value) + best.bound + 2.0F * slack;
    if (!outside && known > reach && other > reach) {
      return best;
    }
  }
  Answer left;
  left.face = why;
  return left;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[Placed_2]] - `references` [EXTRACTED]
- [[answer_at()]] - `calls` [EXTRACTED]
- [[brick_scene.h]] - `contains` [EXTRACTED]
- [[from_box()]] - `calls` [EXTRACTED]
- [[into()_1]] - `calls` [EXTRACTED]
- [[lookup()]] - `calls` [EXTRACTED]
- [[may_look_again()]] - `calls` [INFERRED]
- [[second_look()]] - `calls` [INFERRED]
- [[side_of()_1]] - `calls` [INFERRED]
- [[smaller()]] - `calls` [INFERRED]
- [[turn_out()]] - `calls` [EXTRACTED]
- [[uint32_t_41]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_223