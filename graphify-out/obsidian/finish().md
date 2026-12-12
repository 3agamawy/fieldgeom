---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L987"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# finish()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:987](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:987)

```cpp
// What run() said about the point, with the looks for the end that is missing.
template <Look kLook = kAll>
FG_HOT Answer finish(const View& v, const Point& p, const Slot& s) {
  const Step l = step_at(v, s.step);
  const Near n = near_of(l, p);
  const V deeper = times(l.flip != 0U ? 1.0F : -1.0F, n.hair);  // a hair into the metal
  Answer a{};
  a.step = s.step;
  a.face = n.face;
  a.lo = at_least(s);
  a.hi = (s.facts & kUpper) != 0U ? s.hi : kFar;
  V to = n.to;
  float noise = n.e;
  // The far end: in the metal behind the surface, or in the air. Right at the surface neither end
  // is known, and both are looked for.
  float lost = a.hi == kFar ? 1.0F : (a.lo == -kFar ? -1.0F : 0.0F);
  while (lost != 0.0F) {
    const V behind = sum(n.to, times(lost, deeper));
    const Slot t = run(v, moved(p, behind));
    if (lost > 0.0F ? inside(t) : outside(t)) {
      (lost > 0.0F ? a.hi : a.lo) = lost * most_of(behind);
    } else if constexpr (kLook != kQuick) {
      if (kLook == kEdges || v.edges != nullptr) {
        if (lost > 0.0F ? a.lo > 0.0F : a.hi < 0.0F) {
          close_look(v, p, lost > 0.0F, a, to, noise);
        }
      }
      if constexpr (kLook == kAll) {
        if ((v.edges == nullptr || v.spaces != 0U) && lost > 0.0F && a.lo > 0.0F &&
            a.hi - a.lo > 16.0F * noise) {
          rim_look(v, p, n.e, a, to);
        }
      }
    }
    lost = lost > 0.0F && a.lo == -kFar ? -1.0F : 0.0F;
  }
  a.state = a.hi - a.lo <= 16.0F * noise ? kExact : (a.lo > 0.0F || a.hi < 0.0F ? kSide : kNothing);
  const bool touching = length(to) <= 16.0F * n.e;
  const bool in_air = a.lo > 0.0F || (a.hi >= 0.0F && s.lo + s.hi > 0.0F);
  to = touching ? deeper : to;
  const float one = (touching || in_air ? -1.0F : 1.0F) / length(to);
  a.gx = one * to.x;
  a.gy = one * to.y;
  a.gz = one * to.z;
  return a;
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[at_least()]] - `calls` [EXTRACTED]
- [[close_look()]] - `calls` [EXTRACTED]
- [[evaluate()_1]] - `calls` [EXTRACTED]
- [[inside()_1]] - `calls` [EXTRACTED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[most_of()]] - `calls` [EXTRACTED]
- [[moved()_1]] - `calls` [EXTRACTED]
- [[near_of()_1]] - `calls` [EXTRACTED]
- [[outside()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[rim_look()]] - `calls` [EXTRACTED]
- [[run()_2]] - `calls` [EXTRACTED]
- [[step_at()]] - `calls` [EXTRACTED]
- [[times()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163