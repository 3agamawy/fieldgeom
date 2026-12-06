---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# nearest_on_circle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:116](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:116)

```cpp
Nearest nearest_on_circle(const Stretch& st, const IVec3& p) {
  const IVec3 l = local(st.frame, p);
  const Interval rho = sqrt(sqr(l.x) + sqr(l.y));
  const Interval whole = sqrt(sqr(rho - Interval(st.a)) + sqr(l.z));  // to the full circle
  // On the axis the direction is unknown and the answer is Maybe, as it should be.
  const Tri on = on_stretch(st, l.x, l.y);
  Nearest out;
  if (on == Tri::Yes) {
    const IVec3 u = aim_radial(l);
    out.point = from_frame(st.frame, {Interval(st.a) * u.x, Interval(st.a) * u.y, 0.0});
    out.distance = Interval(whole.lo(), std::max(whole.hi(), norm(p - out.point).hi()));
    out.where = kInside;
    return out;
  }
  // Away from the nearest point of the full circle the distance only grows, so off the stretch
  // the nearer end is the nearest point.
  const Ends e = ends_of(st, p);
  double lo = kInf;
  double hi = kInf;
  offer_ends(e, lo, hi, out.point);
  if (on == Tri::Maybe) {
    lo = std::min(lo, whole.lo());
    out.where |= kInside;
  }
  out.where |= e.e0.lo() <= hi ? kStart : 0;
  out.where |= e.e1.lo() <= hi ? kEnd : 0;
  out.distance = Interval(lo, hi);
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
- [[aim_radial()]] - `calls` [EXTRACTED]
- [[ends_of()]] - `calls` [EXTRACTED]
- [[from_frame()]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[local()]] - `calls` [EXTRACTED]
- [[nearest_on()]] - `calls` [EXTRACTED]
- [[norm()]] - `calls` [INFERRED]
- [[offer_ends()]] - `calls` [EXTRACTED]
- [[on_stretch()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity