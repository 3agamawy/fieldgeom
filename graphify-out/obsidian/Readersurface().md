---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L488"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::surface` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:488](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:488)

```cpp
std::uint32_t Reader::surface(Inst face) {
  const Inst s = follow(face, a_.face_geometry, kNoSurface);
  if (s == kNoInst) return placeholder_surface(brep::SurfaceKind::Unsupported, kNoInst);
  if (std::uint32_t known = 0; built(s, 's', known)) return known;
  const std::string face_text = "face #" + std::to_string(id(face));
  brep::Surface out;
  out.source = src(s);
  std::string_view what;
  const Role r = role(s, &what);
  const double k = ctx_->units.length_to_mm;
  const auto invalid = [&](const char* why) {
    diag(Severity::Error, "step.invalid_geometry", s, label(s) + why, std::string(kNoSurface));
    reported(s);
  };
  if (r == Role::Deferred) {
    out.kind = is(s, Ent::SURFACE_OF_REVOLUTION)         ? brep::SurfaceKind::Revolution
               : is(s, Ent::SURFACE_OF_LINEAR_EXTRUSION) ? brep::SurfaceKind::Extrusion
                                                         : brep::SurfaceKind::BSpline;
    // A B-spline surface lies inside the box of its control points, so its face can be bounded.
    // For a swept surface nothing as simple is known before P5.
    const bool spline = out.kind == brep::SurfaceKind::BSpline;
    diag(Severity::Warning, "step.deferred_surface", s,
         label(s) + " (" + std::string(what) + ") is the surface of " + face_text,
         spline ? "the face is kept and is not evaluated exactly: results near it are bounds only"
                : "the face is kept and is not evaluated: nothing says how far it reaches, so no "
                  "distance to its solid is given");
    reported(s);
    if (spline) {
      out.boxed = surface_box(s, face_text, out.box);
    }
  } else if (r != Role::Known || !is(s, Ent::ELEMENTARY_SURFACE)) {
    const bool recognized = r == Role::Unsupported;
    diag(recognized ? Severity::Warning : Severity::Error,
         recognized ? "step.unsupported_surface" : "step.unexpected_type", s,
         label(s) + (recognized ? " (" + std::string(what) + ") is the surface of " + face_text
                                : " stands where the surface of " + face_text + " is needed"),
         std::string(kNoSurface));
    reported(s);
  } else {
    const Inst position = follow(s, a_.surface_position, kNoSurface);
    double p0 = 0.0;
    double p1 = 0.0;
    if (position == kNoInst) {
      // reported by follow()
    } else if (!frame(position, *ctx_, out.frame)) {
      unusable(s, a_.surface_position, position, kNoSurface);
    } else if (is(s, Ent::PLANE)) {
      out.kind = brep::SurfaceKind::Plane;
    } else if (is(s, Ent::CYLINDRICAL_SURFACE) || is(s, Ent::SPHERICAL_SURFACE)) {
      const bool cylinder = is(s, Ent::CYLINDRICAL_SURFACE);
      if (!number(get(s, cylinder ? a_.cylinder_radius : a_.sphere_radius), p0)) {
        invalid(" lacks a radius");
      } else if (p0 *= k; !(p0 > 0.0) || !std::isfinite(p0)) {
        invalid(" has a radius that is not a positive number");
      } else {
        out.kind = cylinder ? brep::SurfaceKind::Cylinder : brep::SurfaceKind::Sphere;
        out.params[0] = p0;
      }
    } else if (is(s, Ent::CONICAL_SURFACE)) {
      if (!number(get(s, a_.cone_radius), p0) || !number(get(s, a_.cone_semi_angle), p1)) {
        invalid(" lacks its radius or its angle");
      } else {
        p0 *= k;
        p1 *= ctx_->units.angle_to_rad;
        if (!(p0 >= 0.0) || !std::isfinite(p0)) {
          invalid(" has a radius that is not a number from zero upwards");
        } else if (!(p1 > 0.0) || !(p1 < kHalfPi)) {
          invalid(" has a half angle that is not between 0 and 90 degrees");
        } else {
          out.kind = brep::SurfaceKind::Cone;
          out.params[0] = p0;
          out.params[1] = p1;
        }
      }
    } else if (is(s, Ent::TOROIDAL_SURFACE)) {
      if (!number(get(s, a_.major_radius), p0) || !number(get(s, a_.minor_radius), p1)) {
        invalid(" lacks one of its two radii");
      } else {
        p0 *= k;
        p1 *= k;
```
*… 29 more lines: [src/step/reader_geometry.cpp:488-596](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:488)*
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-frame()]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-number()_1]] - `calls` [EXTRACTED]
- [[dot-placeholder_surface()]] - `calls` [EXTRACTED]
- [[dot-remember()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-role()]] - `calls` [EXTRACTED]
- [[dot-src()]] - `calls` [EXTRACTED]
- [[dot-surface_box()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan