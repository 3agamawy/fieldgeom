---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L614"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# meet()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:614](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:614)

```cpp
void meet(const Carrier& first, const Carrier& second, const Box3& where, std::vector<Curve>& out) {
  const bool turned = first.kind > second.kind;
  const Carrier& a = turned ? second : first;
  const Carrier& b = turned ? first : second;
  if (b.kind == SurfaceKind::Plane) {
    const Vec3 d = cross(a.f.z, b.f.z);
    if (norm(d) < kSame) return;
    if (norm(d) < 1e-6) {
      throw Refused{"two flat faces are almost parallel near " + place(a.f.origin)};
    }
    // The point of both planes nearest to the middle of the box.
    const Vec3 m = 0.5 * (where.lo + where.hi);
    Vec3 step;
    solve(a.f.z, b.f.z, unit(d), {-value(a, m), -value(b, m), 0.0}, step);
    add_line(m + step, d, where, out);
    return;
  }
  // Around one axis both surfaces are an outline that turns, and they meet in circles.
  Frame3 axis = b.f;
  if (b.kind == SurfaceKind::Sphere) {
    if (a.kind == SurfaceKind::Sphere) {
      if (norm(b.f.origin - a.f.origin) < kSame) return;
      axis = frame_about(a.f.origin, b.f.origin - a.f.origin);
    } else {
      axis = a.kind == SurfaceKind::Plane ? frame_about(b.f.origin, a.f.z) : a.f;
    }
  }
  Outline oa;
  Outline ob;
  if (outline(a, axis, oa) && outline(b, axis, ob)) {
    std::vector<Flat> points;
    meet_flat(oa, ob, points);
    for (const Flat& p : points) {
      Frame3 f = axis;
      f.origin = axis.origin + p.z * axis.z;
      if (p.p > 1e-6) add_round(CurveKind::Circle, f, p.p, p.p, where, out);
    }
    return;
  }
  if (a.kind == SurfaceKind::Plane && b.kind == SurfaceKind::Cylinder) {
    plane_cylinder(a, b, where, out);
    return;
  }
  if (a.kind == SurfaceKind::Plane && b.kind == SurfaceKind::Cone) {
    const Vec3 tip = b.f.origin - (b.r / b.k) * b.f.z;
    if (std::fabs(value(a, tip)) < kSame) {
      const Vec3 n{dot(a.f.z, b.f.x), dot(a.f.z, b.f.y), dot(a.f.z, b.f.z)};
      const double c = -n.z / (b.k * ring(n));
      if (std::fabs(c) > 1.0 + kSame) return;  // only the tip itself
      const double half = std::acos(std::clamp(c, -1.0, 1.0));
      const double at = std::atan2(n.y, n.x);
      for (const double t : {at + half, at - half}) {
        add_line(tip, b.f.z + b.k * (std::cos(t) * b.f.x + std::sin(t) * b.f.y), where, out, 0.0);
        if (half < 1e-7 || half > 0.5 * kTurn - 1e-7) break;  // the plane touches along one line
      }
      return;
    }
  }
  if (a.kind == SurfaceKind::Plane && b.kind == SurfaceKind::Torus &&
      std::fabs(dot(a.f.z, b.f.z)) < kSame && std::fabs(value(a, b.f.origin)) < kSame) {
    const Vec3 side = unit(cross(a.f.z, b.f.z));
    for (const double s : {1.0, -1.0}) {
      add_round(CurveKind::Circle, frame_about(b.f.origin + (s * b.big) * side, a.f.z), b.r, b.r,
                where, out);
    }
    return;
  }
  if (a.kind == SurfaceKind::Cylinder && b.kind == SurfaceKind::Cylinder) {
    const Vec3 l = to_local(a.f, b.f.origin);
    if (parallel(a.f.z, b.f.z)) {
      Outline ca;
      Outline cb;
      ca.round = cb.round = true;
      ca.r = a.r;
      cb.r = b.r;
      cb.p = l.x;
      cb.z = l.y;
      std::vector<Flat> points;
      meet_flat(ca, cb, points);
      for (const Flat& p : points) {
```
*… 24 more lines: [src/boundary/curves.cpp:614-717](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:614)*
<!-- context:end -->

## Connections
- [[dot-meeting()]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Curve_10]] - `references` [EXTRACTED]
- [[add_line()]] - `calls` [EXTRACTED]
- [[add_round()]] - `calls` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[followed()]] - `calls` [EXTRACTED]
- [[frame_about()]] - `calls` [EXTRACTED]
- [[meet_flat()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[outline()_1]] - `calls` [EXTRACTED]
- [[parallel()]] - `calls` [EXTRACTED]
- [[pipe_and_bend()]] - `calls` [EXTRACTED]
- [[place()_2]] - `calls` [EXTRACTED]
- [[plane_cylinder()]] - `calls` [EXTRACTED]
- [[ring()]] - `calls` [EXTRACTED]
- [[solve()]] - `calls` [EXTRACTED]
- [[to_local_1]] - `calls` [INFERRED]
- [[unit()_3]] - `calls` [EXTRACTED]
- [[value()]] - `calls` [EXTRACTED]
- [[vector_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20