---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:93](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:93)

```cpp
  void surface(const Surface& s, double sense) {
    const Frame3& f = s.frame;
    put(static_cast<std::int64_t>(s.kind));
    if (!is_exact(s.kind) && !is_freeform(m_, s)) return;
    if (s.kind == SurfaceKind::Plane) {
      direction(sense * f.z);
      length(sense * dot(f.origin - frame_->origin, f.z));
      return;
    }
    if (s.kind == SurfaceKind::BSpline) {
      put(sense > 0.0 ? 1 : 0);
      const BSplineSurface& b = m_.spline_surfaces[s.spline];
      put(b.degree_u);
      put(b.degree_v);
      put(b.rows);
      put(static_cast<std::int64_t>(b.points.size()));
      for (const Vec3& p : b.points) point(p);
      weights(b.weights, true);
      knots(b.knots_u, true);
      knots(b.knots_v, true);
      return;
    }
    if (s.kind == SurfaceKind::Revolution || s.kind == SurfaceKind::Extrusion) {
      // Turning z round turns the normal round, and so does the sense of the face.
      direction(sense * f.z);
      const Curve& c = m_.curves[s.curve];
      const auto across = [&](Vec3 v) { return v - dot(v, f.z) * f.z; };
      // The curve is counted in a frame that goes with it where the sweep does not see it: round
      // the axis of a revolution, along the way of an extrusion.
      Frame3 with = *frame_;
      if (s.kind == SurfaceKind::Revolution) {
        with.origin = f.origin + dot(frame_->origin - f.origin, f.z) * f.z;
        point(with.origin);
        std::vector<Vec3> tries = {middle_of(c, with.origin) - with.origin, c.frame.x, c.frame.y};
        if (!is_conic(c.kind) && has_data(m_, c)) {
          for (const Vec3& q : m_.splines[c.spline].points) tries.push_back(q - with.origin);
        }
        Vec3 out = any_perpendicular(f.z);
        for (const Vec3& t : tries) {
          if (norm(across(t)) > 1e-9 * reach_) {
            out = across(t) / norm(across(t));
            break;
          }
        }
        with = Frame3{with.origin, out, cross(f.z, out), f.z};
      } else {
        with.origin = with.origin + dot(middle_of(c, with.origin) - with.origin, f.z) * f.z;
      }
      const Frame3* own = frame_;
      frame_ = &with;
      swept(c);
      frame_ = own;
      return;
    }
    put(sense > 0.0 ? 1 : 0);
    if (s.kind == SurfaceKind::Sphere) {
      point(f.origin);
      length(s.params[0]);
      return;
    }
    if (s.kind == SurfaceKind::Torus) {
      two_way(f.z, reach_);
      point(f.origin);
      length(s.params[0]);
      length(s.params[1]);
      return;
    }
    // The file may name any point of an axis. This is the one nearest to the part's own origin.
    const double along = dot(frame_->origin - f.origin, f.z);
    point(f.origin + along * f.z);
    if (s.kind == SurfaceKind::Cylinder) {
      two_way(f.z, reach_);
      length(s.params[0]);
    } else {  // a cone grows along z
      direction(f.z);
      length(s.params[0] + along * std::tan(s.params[1]));
      length(reach_ * std::tan(s.params[1]));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-direction()]] - `calls` [EXTRACTED]
- [[dot-face()_4]] - `calls` [EXTRACTED]
- [[dot-knots()]] - `calls` [EXTRACTED]
- [[dot-length()_1]] - `calls` [EXTRACTED]
- [[dot-middle_of()]] - `calls` [EXTRACTED]
- [[dot-point()_2]] - `calls` [EXTRACTED]
- [[dot-put()_2]] - `calls` [EXTRACTED]
- [[dot-swept()_1]] - `calls` [EXTRACTED]
- [[dot-two_way()]] - `calls` [EXTRACTED]
- [[dot-weights()]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Surface_19]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[has_data()]] - `calls` [EXTRACTED]
- [[is_conic()]] - `calls` [INFERRED]
- [[is_exact()_1]] - `calls` [INFERRED]
- [[is_freeform()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_41