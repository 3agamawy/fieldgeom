---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Community 7"
location: "L598"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_7
---

# Reader::surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::surface` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:598](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:598)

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
  if (r == Role::Known && is(s, Ent::SWEPT_SURFACE)) {
    const bool turned = is(s, Ent::SURFACE_OF_REVOLUTION);
    if (turned || is(s, Ent::SURFACE_OF_LINEAR_EXTRUSION)) {
      out.kind = turned ? brep::SurfaceKind::Revolution : brep::SurfaceKind::Extrusion;
    }
    if (out.kind != brep::SurfaceKind::Unsupported && swept(s, face_text, out)) {
      use(s);
    } else {
      reported(s);
      unusable(face, a_.face_geometry, s, kNoSurface);
    }
  } else if (r == Role::Deferred || (r == Role::Known && is(s, Ent::B_SPLINE_SURFACE))) {
    out.kind = brep::SurfaceKind::BSpline;
    brep::BSplineSurface data;
    out.boxed = surface_box(s, face_text, data, out.box);
    const std::size_t rows = data.rows;
    const std::size_t columns = rows != 0 ? data.points.size() / rows : 0;
    const std::uint32_t most = brep::kMaxSurfaceDegree;
    if (r == Role::Deferred) {
      diag(Severity::Warning, "step.deferred_surface", s,
           label(s) + " (" + std::string(what) + ") is the surface of " + face_text,
           std::string(kOnlyItsBox));
    } else if (out.boxed && (data.degree_u > most || data.degree_v > most)) {
      diag(Severity::Warning, "step.unsupported_surface", s,
           label(s) + " has degree " + std::to_string(std::max(data.degree_u, data.degree_v)) +
               ": surfaces are evaluated up to degree " + std::to_string(most) +
               ". It is the surface of " + face_text,
           std::string(kOnlyItsBox));
    } else if (out.boxed &&
               knots_of(s, a_.u_multiplicities, a_.u_knots, rows, data.degree_u, kOnlyItsBox,
                        data.knots_u) &&
               knots_of(s, a_.v_multiplicities, a_.v_knots, columns, data.degree_v, kOnlyItsBox,
                        data.knots_v)) {
      out.spline = static_cast<std::uint32_t>(part_->model.spline_surfaces.size());
      part_->model.spline_surfaces.push_back(std::move(data));
      use(s);
    }
    if (out.spline == brep::kNoIndex) reported(s);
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
```
*… 51 more lines: [src/step/reader_geometry.cpp:598-728](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:598)*
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-frame()]] - `calls` [EXTRACTED]
- [[dot-get()_4]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-knots_of()]] - `calls` [EXTRACTED]
- [[dot-label()_1]] - `calls` [EXTRACTED]
- [[dot-number()_1]] - `calls` [EXTRACTED]
- [[dot-placeholder_surface()]] - `calls` [EXTRACTED]
- [[dot-remember()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-role()]] - `calls` [EXTRACTED]
- [[dot-src()]] - `calls` [EXTRACTED]
- [[dot-surface_box()]] - `calls` [EXTRACTED]
- [[dot-swept()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[dot-use()_7]] - `calls` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_105]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_7