---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Community 7"
location: "L137"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_7
---

# Reader::curve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::curve` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:137](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:137)

```cpp
std::uint32_t Reader::curve(Inst edge) {
  Inst c = follow(edge, a_.edge_geometry, kNoCurve);
  if (c == kNoInst) return placeholder_curve(brep::CurveKind::Unsupported, kNoInst);
  // A curve may come wrapped: with its images on the two surfaces, or trimmed.
  for (int depth = 0; depth < 8; ++depth) {
    Inst inner = kNoInst;
    if (is(c, Ent::SURFACE_CURVE)) {
      inner = follow(c, a_.curve_3d, kNoCurve);
    } else if (is(c, Ent::TRIMMED_CURVE)) {
      inner = follow(c, a_.basis_curve, kNoCurve);
    } else {
      break;
    }
    if (inner == kNoInst) return placeholder_curve(brep::CurveKind::Unsupported, c);
    use(c);
    c = inner;
  }
  if (std::uint32_t known = 0; built(c, 'c', known)) return known;
  const std::string edge_text = "edge #" + std::to_string(id(edge));
  brep::Curve out;
  out.source = src(c);
  std::string_view what;
  const Role r = role(c, &what);
  bool done = false;
  const bool spline_curve = is(c, Ent::B_SPLINE_CURVE);
  if (r == Role::Deferred || (r == Role::Known && spline_curve)) {
    out.kind = brep::CurveKind::BSpline;
    if (spline_curve) out.spline = spline(c);
    if (r == Role::Deferred) {
      // It carries a type that is not read yet. Its data were read all the same, where it has
      // them, so that the edge can be drawn and measured.
      diag(Severity::Warning, "step.deferred_curve", c,
           label(c) + " (" + std::string(what) + ") is the curve of " + edge_text,
           std::string(kBoundsOnly));
      reported(c);
    } else if (out.spline == brep::kNoIndex) {
      reported(c);  // spline() said why
    } else if (const std::uint32_t degree = part_->model.splines[out.spline].degree;
               degree > brep::kMaxCurveDegree) {
      diag(Severity::Warning, "step.unsupported_curve", c,
           label(c) + " has degree " + std::to_string(degree) +
               ": curves are evaluated up to degree " + std::to_string(brep::kMaxCurveDegree),
           std::string(kBoundsOnly));
      reported(c);
    } else {
      use(c);
    }
    done = true;
  } else if (r != Role::Known || is(c, Ent::PCURVE) || !is(c, Ent::CURVE)) {
    const bool pcurve = r == Role::Known && is(c, Ent::PCURVE);
    const bool recognized = r == Role::Unsupported || pcurve;
    diag(recognized ? Severity::Warning : Severity::Error,
         recognized ? "step.unsupported_curve" : "step.unexpected_type", c,
         label(c) +
             (pcurve ? " gives the curve of " + edge_text + " only in the parameters of a surface"
              : recognized ? " (" + std::string(what) + ") is the curve of " + edge_text
                           : " stands where the curve of " + edge_text + " is needed"),
         std::string(kNoCurve));
    reported(c);
    done = true;
  } else if (is(c, Ent::LINE)) {
    const Inst p = follow(c, a_.line_pnt, kNoCurve);
    const Inst v = follow(c, a_.line_dir, kNoCurve);
    Vec3 origin;
    Vec3 d;
    if (p != kNoInst && v != kNoInst) {
      const Inst dir = is(v, Ent::VECTOR) ? follow(v, a_.vector_orientation, kNoCurve) : kNoInst;
      if (!is(v, Ent::VECTOR)) {
        diag(Severity::Error, "step.unexpected_type", v,
             label(v) + " stands where the direction of a line is needed", std::string(kNoCurve));
        reported(v);
        unusable(c, a_.line_dir, v, kNoCurve);
      } else if (dir == kNoInst) {
        unusable(c, a_.line_dir, v, kNoCurve);
      } else if (!point3(p, *ctx_, origin)) {
        unusable(c, a_.line_pnt, p, kNoCurve);
      } else if (!direction3(dir, d)) {
        unusable(c, a_.line_dir, v, kNoCurve);
      } else if (const double n = norm(d); !(n > 0.0) || !std::isfinite(n)) {
        diag(Severity::Error, "step.invalid_geometry", c,
```
*… 72 more lines: [src/step/reader_geometry.cpp:137-288](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:137)*
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-direction3()]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-frame()]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-number()_1]] - `calls` [EXTRACTED]
- [[dot-placeholder_curve()]] - `calls` [EXTRACTED]
- [[dot-point3()]] - `calls` [EXTRACTED]
- [[dot-remember()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-role()]] - `calls` [EXTRACTED]
- [[dot-spline()]] - `calls` [EXTRACTED]
- [[dot-src()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[dot-use()_1]] - `calls` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_7