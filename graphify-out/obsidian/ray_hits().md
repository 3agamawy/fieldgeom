---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Fixture Generator Geometry"
location: "L575"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# ray_hits()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:575](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:575)

```cpp
bool ray_hits(const SurfaceGeom& g, const Vec3& p, const Vec3& d, std::vector<Interval>& t,
              bool* starts_on) {
  t.clear();
  if (starts_on != nullptr) {
    *starts_on = false;
  }
  const IVec3 o = local(g.frame, IVec3(p));
  const IVec3 dw(d);
  const IVec3 v{dot(dw, IVec3(g.frame.x)), dot(dw, IVec3(g.frame.y)), dot(dw, IVec3(g.frame.z))};
  const Interval r(g.r);
  switch (g.kind) {
    case SurfaceKind::Plane: {
      if (!(v.z.lo() > 0.0 || v.z.hi() < 0.0)) {
        return false;
      }
      const Interval at = -o.z / v.z;
      if (at.lo() > 0.0) {
        t.push_back(at);
        return true;
      }
      if (at.hi() < 0.0) {
        return true;
      }
      if (starts_on == nullptr) {
        return false;
      }
      *starts_on = true;
      return true;
    }
    case SurfaceKind::Sphere:
      return quadratic(sqr_norm(v), dot(o, v), sqr_norm(o) - sqr(r), t, starts_on);
    case SurfaceKind::Cylinder:
      return quadratic(sqr(v.x) + sqr(v.y), o.x * v.x + o.y * v.y, sqr(o.x) + sqr(o.y) - sqr(r), t,
                       starts_on);
    case SurfaceKind::Cone: {
      // Both halves of the double cone answer the quadratic. Only the half whose radius
      // r + k v is positive is the surface.
      const Interval k(g.k);
      const Interval w0 = r + k * o.z;
      std::vector<Interval> both;
      if (!quadratic(sqr(v.x) + sqr(v.y) - sqr(k * v.z), o.x * v.x + o.y * v.y - k * w0 * v.z,
                     sqr(o.x) + sqr(o.y) - sqr(w0), both, starts_on)) {
        return false;
      }
      for (const Interval& at : both) {
        const Interval radius = w0 + k * v.z * at;
        if (radius.lo() > 0.0) {
          t.push_back(at);
        } else if (!(radius.hi() < 0.0)) {
          return false;
        }
      }
      return true;
    }
    case SurfaceKind::Torus: {
      // Measured from the point of the ray nearest to the centre, which keeps the numbers of
      // the degree-four equation as small as they can be.
      const double shift = -dot(o, v).mid();
      const IVec3 s = o + Interval(shift) * v;
      const Interval big2 = sqr(Interval(g.big));
      const Interval a2 = sqr_norm(v);
      const Interval n = dot(s, v);
      const Interval m = sqr_norm(s);
      const Interval gg = m + big2 - sqr(r);
      const Interval four(4.0);
      const Interval c[5] = {
          sqr(gg) - four * big2 * (sqr(s.x) + sqr(s.y)),
          four * n * gg - Interval(8.0) * big2 * (s.x * v.x + s.y * v.y),
          four * sqr(n) + Interval(2.0) * a2 * gg - four * big2 * (sqr(v.x) + sqr(v.y)),
          four * a2 * n,
          sqr(a2),
      };
      // The torus lies inside a ball about its centre, and the ray is inside that ball only
      // on a stretch around the nearest point.
      const double ball = 1.01 * (g.big + g.r);
      const double half = ball * ball - m.lo();
      if (!(half > 0.0)) {
        return true;
      }
      const double reach = 1.01 * std::sqrt(half) + 1e-6;
```
*… 19 more lines: [src/brep/kernel.cpp:575-673](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:575)*
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[by_rays()]] - `calls` [INFERRED]
- [[dot()]] - `calls` [INFERRED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[local()]] - `calls` [EXTRACTED]
- [[quadratic()]] - `calls` [EXTRACTED]
- [[roots()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqr_norm()]] - `calls` [INFERRED]
- [[vector_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry