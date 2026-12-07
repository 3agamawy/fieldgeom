---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L146"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Brief_Phases_and_Plan
---

# stretch_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:146](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:146)

```cpp
// A box around the stretch an edge covers. An arc of less than half a turn stays within its
// height of the straight line between its ends, which is a much smaller box than its circle's.
Box3 stretch_box(const Stretch& st) {
  const Box3 whole = box_of(st);
  if (st.kind != CurveKind::Circle || st.sweep != Sweep::Minor) {
    return whole;
  }
  const IVec3 a = start_of(st);
  const IVec3 b = end_of(st);
  const Interval half = Interval(0.5) * norm(b - a);
  const Interval rest = max(sqr(Interval(st.a)) - sqr(half), Interval(0.0));
  const Box3 arc = inflate(hull(a, b), (Interval(st.a) - sqrt(rest)).hi()).box();
  return {{std::max(whole.lo.x, arc.lo.x), std::max(whole.lo.y, arc.lo.y),
           std::max(whole.lo.z, arc.lo.z)},
          {std::min(whole.hi.x, arc.hi.x), std::min(whole.hi.y, arc.hi.y),
           std::min(whole.hi.z, arc.hi.z)}};
}
```
<!-- context:end -->

## Connections
- [[dot-hierarchies()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[box_of()]] - `calls` [INFERRED]
- [[end_of()_1]] - `calls` [INFERRED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[inflate()]] - `calls` [INFERRED]
- [[norm()_4]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[start_of()_1]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Brief_Phases_and_Plan