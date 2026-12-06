---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L149"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# nearest_on_ellipse()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:149](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:149)

```cpp
// The nearest point of an ellipse is where the line to p is perpendicular to the ellipse. With
// (cos t, sin t) = +-((1 - w^2), 2 w) / (1 + w^2), w in [-1, 1], that condition is a polynomial of
// degree four in w, one for each sign. Its roots are enclosed, and each is a candidate.
Nearest nearest_on_ellipse(const Stretch& st, const IVec3& p) {
  const IVec3 l = local(st.frame, p);
  const Interval a(st.a);
  const Interval b(st.b);
  const Interval A = a * l.x;
  const Interval B = b * l.y;
  const Interval E = sqr(b) - sqr(a);
  const Interval two(2.0);
  Nearest out;
  double lo = kInf;
  double hi = kInf;
  double inside_lo = kInf;
  std::vector<Root> found;
  for (const double sign : {1.0, -1.0}) {
    const Interval sg(sign);
    const Interval c[5] = {-(sg * B), two * E + sg * two * A, Interval(0.0), sg * two * A - two * E,
                           sg * B};
    roots(c, -1.0, 1.0, found);
    for (const Root& root : found) {
      const Interval& w = root.x;
      const Interval den = Interval(1.0) + sqr(w);
      const Interval cs = sg * (Interval(1.0) - sqr(w));
      const Interval sn = sg * two * w;
      const Tri on = on_stretch(st, cs, sn);
      if (on == Tri::No) {
        continue;
      }
      const auto squared = [&](const Interval& x) {
        const Interval d = Interval(1.0) + sqr(x);
        return sqr(a * (sg * (Interval(1.0) - sqr(x)) / d) - l.x) +
               sqr(b * (sg * two * x / d) - l.y) + sqr(l.z);
      };
      // Twice: straight, and from the middle with the slope 4 P(w) / (1 + w^2)^3, which is
      // nearly zero at a root. The second is the tighter one on a wide interval.
      Interval f = squared(w);
      const Interval mid(w.mid());
      const Interval slope = Interval(4.0) * horner(c, w) / (den * den * den);
      if (Interval lean = squared(mid) + slope * (w - mid); intersect(lean, f)) {
        f = lean;
      }
      const Interval d = sqrt(max(f, Interval(0.0)));
      lo = std::min(lo, d.lo());
      inside_lo = std::min(inside_lo, d.lo());
      if (on == Tri::Yes && d.hi() < hi) {
        hi = d.hi();
        out.point = from_frame(st.frame, {a * (cs / den), b * (sn / den), 0.0});
      }
    }
  }
  Ends e;
  if (st.sweep != Sweep::Full) {
    e = ends_of(st, p);
    offer_ends(e, lo, hi, out.point);
    out.where |= e.e0.lo() <= hi ? kStart : 0;
    out.where |= e.e1.lo() <= hi ? kEnd : 0;
  } else if (!(hi < kInf)) {
    // Cannot happen for a closed curve, which always has a nearest point. Kept honest anyway.
    out.point = start_of(st);
    hi = norm(p - out.point).hi();
    lo = std::min(lo, 0.0);
  }
  out.where |= inside_lo <= hi ? kInside : 0;
  out.distance = Interval(std::min(lo, hi), hi);
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Nearest_2]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[ends_of()]] - `calls` [EXTRACTED]
- [[from_frame()]] - `calls` [EXTRACTED]
- [[horner()]] - `calls` [EXTRACTED]
- [[intersect()]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[local()]] - `calls` [EXTRACTED]
- [[nearest_on()]] - `calls` [EXTRACTED]
- [[norm()]] - `calls` [INFERRED]
- [[offer_ends()]] - `calls` [EXTRACTED]
- [[on_stretch()]] - `calls` [EXTRACTED]
- [[roots()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[start_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity