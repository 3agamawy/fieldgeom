---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Fixture Generator Geometry"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# arc_between()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:77](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:77)

```cpp
// The part of a turn from one direction to another, the way the angle grows.
bool arc_between(const Dir2& from, const Dir2& to, Stretch& out) {
  out.kind = CurveKind::Circle;
  out.d0 = from;
  out.d1 = to;
  const Interval turn = Interval(from.c) * Interval(to.s) - Interval(from.s) * Interval(to.c);
  if (turn.lo() > 0.0) {
    out.sweep = Sweep::Minor;
  } else if (turn.hi() < 0.0) {
    out.sweep = Sweep::Major;
  } else if (from.c * to.c + from.s * to.s < 0.0) {
    out.sweep = Sweep::Half;
  } else {
    return false;
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Dir2]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[prepare_torus()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry