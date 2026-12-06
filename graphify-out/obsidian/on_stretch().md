---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L245"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# on_stretch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:245](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:245)

```cpp
Tri on_stretch(const Stretch& st, const Interval& c, const Interval& s) {
  if (st.sweep == Sweep::Full) {
    return Tri::Yes;
  }
  // Each is positive when the direction is on the stretch's side of that end.
  const Interval a = Interval(st.d0.c) * s - Interval(st.d0.s) * c;
  const Interval b = c * Interval(st.d1.s) - s * Interval(st.d1.c);
  switch (st.sweep) {
    case Sweep::Minor:
      if (a.lo() > 0.0 && b.lo() > 0.0) {
        return Tri::Yes;
      }
      return (a.hi() < 0.0 || b.hi() < 0.0) ? Tri::No : Tri::Maybe;
    case Sweep::Half:
      return a.lo() > 0.0 ? Tri::Yes : (a.hi() < 0.0 ? Tri::No : Tri::Maybe);
    default:  // Major: what is left out is less than half a turn
      if (a.lo() > 0.0 || b.lo() > 0.0) {
        return Tri::Yes;
      }
      return (a.hi() < 0.0 && b.hi() < 0.0) ? Tri::No : Tri::Maybe;
  }
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [INFERRED]
- [[Tri]] - `references` [EXTRACTED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[in_torus()]] - `calls` [INFERRED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[nearest_on_circle()]] - `calls` [EXTRACTED]
- [[nearest_on_ellipse()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity