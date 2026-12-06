---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L344"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:344](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:344)

```cpp
Foot foot(const SurfaceGeom& g, const Vec3& p) {
  const IVec3 l = local(g.frame, IVec3(p));
  const Interval r(g.r);
  Foot out;
  IVec3 q;           // the point, in the frame
  IVec3 n;           // the normal there, in the frame
  Interval formula;  // the distance to the whole surface, in closed form
  switch (g.kind) {
    case SurfaceKind::Plane:
      q = {l.x, l.y, 0.0};
      n = IVec3(Vec3{0.0, 0.0, 1.0});
      out.side = l.z;
      formula = abs(l.z);
      break;
    case SurfaceKind::Sphere: {
      const IVec3 u = aim(l.x, l.y, l.z);
      q = r * u;
      n = u;
      out.side = norm(l) - r;
      formula = abs(out.side);
      break;
    }
    case SurfaceKind::Cylinder: {
      const IVec3 u = aim_radial(l);
      q = {r * u.x, r * u.y, l.z};
      n = u;
      out.side = sqrt(sqr(l.x) + sqr(l.y)) - r;
      formula = abs(out.side);
      break;
    }
    case SurfaceKind::Cone: {
      // In the half plane through the axis and p the cone is a straight line from its apex.
      const Interval k(g.k);
      const Interval c1 = Interval(1.0) / sqrt(Interval(1.0) + sqr(k));  // cosine of the half angle
      const Interval s1 = k * c1;
      const Interval apex = -r / k;
      const Interval up = l.z - apex;
      const Interval rho = sqrt(sqr(l.x) + sqr(l.y));
      const Interval along = rho * s1 + up * c1;   // along that line, from the apex
      const Interval across = rho * c1 - up * s1;  // off it, away from the axis
      const IVec3 u = aim_radial(l);
      if (along.lo() > 0.0) {
        q = {along * s1 * u.x, along * s1 * u.y, apex + along * c1};
        n = {c1 * u.x, c1 * u.y, -s1};
        out.side = across;
        formula = abs(across);
      } else {
        // Behind the apex, or too close to that to tell: the apex itself.
        const Interval tip = sqrt(sqr(rho) + sqr(up));
        q = {0.0, 0.0, apex};
        n = IVec3(Vec3{0.0, 0.0, -1.0});
        out.apex = true;
        out.side = along.hi() < 0.0 ? tip : hull(across, tip);
        formula = along.hi() < 0.0 ? tip : hull(abs(across), tip);
      }
      break;
    }
    default: {  // Torus
      const IVec3 u = aim_radial(l);
      const Interval m1 = sqrt(sqr(l.x) + sqr(l.y)) - Interval(g.big);
      // From the tube's centre circle towards p: (away from the axis, along the axis).
      const IVec3 w = aim(m1, l.z, Interval(0.0));
      const Interval ring = Interval(g.big) + r * w.x;
      q = {ring * u.x, ring * u.y, r * w.y};
      n = {w.x * u.x, w.x * u.y, w.y};
      out.side = sqrt(sqr(m1) + sqr(l.z)) - r;
      formula = abs(out.side);
      break;
    }
  }
  out.point = from_frame(g.frame, q);
  out.normal = turned(g.frame, n);
  // The closed form is the distance. The upper end also covers the point that is returned,
  // which matters where a stand-in direction was used.
  out.distance = Interval(formula.lo(), std::max(formula.hi(), norm(l - q).hi()));
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[aim()]] - `calls` [EXTRACTED]
- [[aim_radial()]] - `calls` [EXTRACTED]
- [[from_frame()]] - `calls` [EXTRACTED]
- [[hull()_1]] - `calls` [INFERRED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[local()]] - `calls` [EXTRACTED]
- [[norm()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[turned()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity