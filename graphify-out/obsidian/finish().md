---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 188"
location: "L625"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# finish()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:625](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:625)

```cpp
// What run() said about the point, with the looks for the end that is missing.
FG_HD Answer finish(const View& v, const Point& p, const Slot& s) {
  const Step l = step_at(v, s.step);
  const Near n = near_of(l, p);
  const V deeper = times(l.flip != 0U ? 1.0F : -1.0F, n.hair);  // a hair into the metal
  Answer a{};
  a.step = s.step;
  a.face = n.face;
  a.lo = at_least(s);
  a.hi = (s.facts & kUpper) != 0U ? s.hi : kFar;
  V to = n.to;
  if (a.hi == kFar) {
    const V metal = sum(n.to, deeper);
    if (inside(run(v, moved(p, metal)))) {
      a.hi = most_of(metal);
    } else if (a.lo > 0.0F) {
      Hint h;
      run(v, p, h);
      a.lo = max_of(a.lo, h.lo);
      const float far = length(h.line);
      if (far > 0.0F) {
        const V edge = times(1.0F + 8.0F * h.e / far, h.line);
        if (inside(run(v, moved(p, edge)))) {
          a.hi = most_of(edge);
          to = h.line;
        }
      }
      if (h.has && a.hi - a.lo > 12.0F * n.e) {
        // The rim is on from c to the next shape.
        const Point c = moved(p, h.to);
        const Slot t = run(v, c);
        const Step next = step_at(v, t.step);
        const Near m = near_of(next, c);
        const float way = length(h.to);
        const float down = max_of(way - 2.0F * h.e - h.slack, 0.0F);
        const float aside = max_of(at_least(t) - 2.0F * h.e - h.slack, 0.0F);
        a.lo = max_of(a.lo, min_of((1.0F - 1.0e-6F) * length(down, aside), h.other));
        const V rim = sum(h.to, m.to);
        const V behind = sum(sum(rim, times(next.flip != 0U ? 1.0F : -1.0F, m.hair)),
                             times(2.5F * h.e / way, h.to));
        if (most_of(behind) < a.hi && inside(run(v, moved(p, behind)))) {
          a.hi = most_of(behind);
          to = rim;
          a.step = t.step;
          a.face = m.face;
        }
      }
    }
  } else if (a.lo == -kFar) {
    const V air = sum(n.to, times(-1.0F, deeper));
    if (outside(run(v, moved(p, air)))) {
      a.lo = -most_of(air);
    }
  }
  a.state = a.hi - a.lo <= 16.0F * n.e ? kExact : (a.lo > 0.0F || a.hi < 0.0F ? kSide : kNothing);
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
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[at_least()]] - `calls` [EXTRACTED]
- [[evaluate()_1]] - `calls` [EXTRACTED]
- [[inside()_1]] - `calls` [EXTRACTED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[min_of()]] - `calls` [EXTRACTED]
- [[most_of()]] - `calls` [EXTRACTED]
- [[moved()]] - `calls` [EXTRACTED]
- [[near_of()_1]] - `calls` [EXTRACTED]
- [[outside()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[run()_1]] - `calls` [EXTRACTED]
- [[step_at()]] - `calls` [EXTRACTED]
- [[times()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188