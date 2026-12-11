---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L945"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# rim_look()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:945](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:945)

```cpp
// The distance to the metal by the rim of a hole, for a design whose edges are not all known. `e`:
// how exact the nearest place of the one shape is.
FG_HOT void rim_look(const View& v, const Point& p, float e, Answer& a, V& to) {
  Hint h;
  run(v, p, h);
  a.lo = max_of(a.lo, h.lo);
  const float far = length(h.line);
  if (far > 0.0F) {
    const V edge = times(1.0F + 8.0F * h.e / far, h.line);
    if (most_of(edge) < a.hi && inside(run(v, moved(p, edge)))) {
      a.hi = most_of(edge);
      to = h.line;
    }
  }
  if (h.has && a.hi - a.lo > 12.0F * e) {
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
    const V behind =
        sum(sum(rim, times(next.flip != 0U ? 1.0F : -1.0F, m.hair)), times(2.5F * h.e / way, h.to));
    if (most_of(behind) < a.hi && inside(run(v, moved(p, behind)))) {
      a.hi = most_of(behind);
      to = rim;
      a.step = t.step;
      a.face = m.face;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Answer_1]] - `references` [EXTRACTED]
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[at_least()]] - `calls` [EXTRACTED]
- [[finish()]] - `calls` [EXTRACTED]
- [[inside()_2]] - `calls` [EXTRACTED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[min_of()]] - `calls` [EXTRACTED]
- [[most_of()]] - `calls` [EXTRACTED]
- [[moved()_2]] - `calls` [EXTRACTED]
- [[near_of()_1]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[run()_2]] - `calls` [EXTRACTED]
- [[step_at()]] - `calls` [EXTRACTED]
- [[times()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163