---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Geometry Reader"
location: "L131"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# Reader::curve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::curve` · in [[reader_geometry.cpp]] · [src/step/reader_geometry.cpp:131](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:131)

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
  if (r == Role::Deferred) {
    out.kind = brep::CurveKind::BSpline;
    diag(Severity::Warning, "step.deferred_curve", c,
         label(c) + " (" + std::string(what) + ") is the curve of " + edge_text,
         "the edge is kept and is not evaluated exactly: results near it are bounds only");
    reported(c);
    // Its data are read all the same, so that the edge can be drawn and measured.
    if (is(c, Ent::B_SPLINE_CURVE)) out.spline = spline(c);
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
             label(c) + " has a direction of length zero", std::string(kNoCurve));
        reported(c);
      } else {
        out.kind = brep::CurveKind::Line;
        out.frame.origin = origin;
        out.frame.x = d / n;
        out.frame.y = any_perpendicular(out.frame.x);
        out.frame.z = cross(out.frame.x, out.frame.y);
        use(c);
        use(v);
      }
    }
    done = true;
  }
  if (!done) {
```
*… 41 more lines: [src/step/reader_geometry.cpp:131-251](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp:131)*
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-direction3()]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-frame()]] - `calls` [EXTRACTED]
- [[dot-get()]] - `calls` [EXTRACTED]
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
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[cross()_1]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[reader_geometry.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Geometry_Reader