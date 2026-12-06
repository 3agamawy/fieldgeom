---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# nearest_on_line()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:70](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:70)

```cpp
Nearest nearest_on_line(const Stretch& st, const IVec3& p) {
  const IVec3 l = local(st.frame, p);
  Nearest out;
  const Interval t = clamp(l.x, st.t0, st.t1);
  const bool inside = l.x.lo() > st.t0 && l.x.hi() < st.t1;
  // Strictly between the ends the nearest point is the foot of the perpendicular.
  const Interval along = inside ? Interval(0.0) : l.x - t;
  out.distance = sqrt(sqr(along) + sqr(l.y) + sqr(l.z));
  out.point = point_at(st, t);
  if (l.x.hi() > st.t0 && l.x.lo() < st.t1) {
    out.where |= kInside;
  }
  if (l.x.lo() <= st.t0) {
    out.where |= kStart;
  }
  if (l.x.hi() >= st.t1) {
    out.where |= kEnd;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Nearest_3]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[clamp()]] - `calls` [INFERRED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[local()]] - `calls` [EXTRACTED]
- [[nearest_on()]] - `calls` [EXTRACTED]
- [[point_at()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity