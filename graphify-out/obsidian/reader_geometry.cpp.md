---
source_file: "src/step/reader_geometry.cpp"
type: "code"
community: "Geometry Reader"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# reader_geometry.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/step/reader_geometry.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_geometry.cpp) · 494 lines

Recent commits:

- 2026-12-03 · `2e072c1` · P1: B-spline edge curves read as data, edges as polylines, extents
- 2026-12-03 · `02b021f` · P1: 10,000 corrupted copies through the whole reader, and the crash they found
- 2026-12-03 · `db82070` · P1 (in progress): STEP reader, B-rep checks and importer interface

Opening comment:

```cpp
// Points, directions, placements, curves and surfaces.
```

> [!abstract]- Full source (494 lines)
> ```cpp
> // Points, directions, placements, curves and surfaces.
> #include <cmath>
>
> #include "reader_impl.h"
>
> namespace fg::step {
> namespace {
>
> constexpr double kHalfPi = 1.5707963267948966192313216916398;
> constexpr std::string_view kBelow = "what refers to it cannot be used";
> constexpr std::string_view kNoCurve =
>     "the edge is kept without its curve: results near it are bounds only";
> constexpr std::string_view kNoSurface =
>     "the face is kept without its surface: results near it are bounds only";
> constexpr std::string_view kNoData =
>     "the edge is kept and cannot be drawn or measured: only its two ends are known";
> constexpr std::int64_t kMaxSplineDegree = 32;  // what brep::point_at evaluates
>
> }  // namespace
>
> bool Reader::point3(Inst p, const Context& c, Vec3& out) {
>   if (!is(p, Ent::CARTESIAN_POINT)) {
>     diag(Severity::Error, "step.unexpected_type", p, label(p) + " stands where a point is needed",
>          std::string(kBelow));
>     reported(p);
>     return false;
>   }
>   const auto coords = list(get(p, a_.coordinates));
>   double v[3] = {0.0, 0.0, 0.0};
>   if (coords.size() != 3 || !number(&coords[0], v[0]) || !number(&coords[1], v[1]) ||
>       !number(&coords[2], v[2])) {
>     diag(Severity::Error, "step.invalid_instance", p, label(p) + " does not have three coordinates",
>          std::string(kBelow));
>     reported(p);
>     return false;
>   }
>   const double k = c.units.length_to_mm;
>   out = {v[0] * k, v[1] * k, v[2] * k};
>   if (!is_finite(out)) {
>     diag(Severity::Error, "step.invalid_geometry", p,
>          label(p) + " lies too far away to be a number in millimetres", std::string(kBelow));
>     reported(p);
>     return false;
>   }
>   use(p);
>   return true;
> }
>
> bool Reader::direction3(Inst d, Vec3& out) {
>   if (!is(d, Ent::DIRECTION)) {
>     diag(Severity::Error, "step.unexpected_type", d,
>          label(d) + " stands where a direction is needed", std::string(kBelow));
>     reported(d);
>     return false;
>   }
>   const auto ratios = list(get(d, a_.direction_ratios));
>   double v[3] = {0.0, 0.0, 0.0};
>   if (ratios.size() != 3 || !number(&ratios[0], v[0]) || !number(&ratios[1], v[1]) ||
>       !number(&ratios[2], v[2])) {
>     diag(Severity::Error, "step.invalid_instance", d, label(d) + " does not have three components",
>          std::string(kBelow));
>     reported(d);
>     return false;
>   }
>   out = {v[0], v[1], v[2]};
>   use(d);
>   return true;
> }
>
> // An AXIS2_PLACEMENT_3D as a frame. The axis defaults to z. The reference direction defaults to
> // x, or to y when the axis runs along x, and need not be perpendicular to the axis.
> bool Reader::frame(Inst placement, const Context& c, Frame3& out) {
>   if (!is(placement, Ent::AXIS2_PLACEMENT_3D)) {
>     diag(Severity::Error, "step.unexpected_type", placement,
>          label(placement) + " stands where a placement in space is needed", std::string(kBelow));
>     reported(placement);
>     return false;
>   }
>   const Inst location = follow(placement, a_.location, kBelow);
>   const Inst axis = follow_optional(placement, a_.axis, kBelow);
>   const Inst ref = follow_optional(placement, a_.ref_direction, kBelow);
>   if (location == kNoInst || axis == kFailed || ref == kFailed) return false;
>   Vec3 origin;
>   Vec3 z{0.0, 0.0, 1.0};
>   Vec3 x{1.0, 0.0, 0.0};
>   if (!point3(location, c, origin)) {
>     unusable(placement, a_.location, location, kBelow);
>     return false;
>   }
>   if (axis != kNoInst && !direction3(axis, z)) {
>     unusable(placement, a_.axis, axis, kBelow);
>     return false;
>   }
>   if (ref != kNoInst) {
>     if (!direction3(ref, x)) {
>       unusable(placement, a_.ref_direction, ref, kBelow);
>       return false;
>     }
>   } else if (std::fabs(z.y) <= 1e-12 * std::fabs(z.x) && std::fabs(z.z) <= 1e-12 * std::fabs(z.x)) {
>     x = {0.0, 1.0, 0.0};
>   }
>   double skew = 0.0;
>   if (!make_frame(origin, z, x, out, skew)) {
>     diag(
>         Severity::Error, "step.invalid_geometry", placement,
>         label(placement) + ": its axis or its reference direction is zero, or the two are parallel",
>         std::string(kBelow));
>     reported(placement);
>     return false;
>   }
>   use(placement);
>   return true;
> }
>
> std::uint32_t Reader::placeholder_curve(brep::CurveKind kind, Inst source) {
>   brep::Curve c;
>   c.kind = kind;
>   if (source != kNoInst) c.source = src(source);
>   part_->model.curves.push_back(c);
>   return static_cast<std::uint32_t>(part_->model.curves.size() - 1);
> }
>
> std::uint32_t Reader::placeholder_surface(brep::SurfaceKind kind, Inst source) {
>   brep::Surface s;
>   s.kind = kind;
>   if (source != kNoInst) s.source = src(source);
>   part_->model.surfaces.push_back(s);
>   return static_cast<std::uint32_t>(part_->model.surfaces.size() - 1);
> }
>
> std::uint32_t Reader::curve(Inst edge) {
>   Inst c = follow(edge, a_.edge_geometry, kNoCurve);
>   if (c == kNoInst) return placeholder_curve(brep::CurveKind::Unsupported, kNoInst);
>   // A curve may come wrapped: with its images on the two surfaces, or trimmed.
>   for (int depth = 0; depth < 8; ++depth) {
>     Inst inner = kNoInst;
>     if (is(c, Ent::SURFACE_CURVE)) {
>       inner = follow(c, a_.curve_3d, kNoCurve);
>     } else if (is(c, Ent::TRIMMED_CURVE)) {
>       inner = follow(c, a_.basis_curve, kNoCurve);
>     } else {
>       break;
>     }
>     if (inner == kNoInst) return placeholder_curve(brep::CurveKind::Unsupported, c);
>     use(c);
>     c = inner;
>   }
>   if (std::uint32_t known = 0; built(c, 'c', known)) return known;
>   const std::string edge_text = "edge #" + std::to_string(id(edge));
>   brep::Curve out;
>   out.source = src(c);
>   std::string_view what;
>   const Role r = role(c, &what);
>   bool done = false;
>   if (r == Role::Deferred) {
>     out.kind = brep::CurveKind::BSpline;
>     diag(Severity::Warning, "step.deferred_curve", c,
>          label(c) + " (" + std::string(what) + ") is the curve of " + edge_text,
>          "the edge is kept and is not evaluated exactly: results near it are bounds only");
>     reported(c);
>     // Its data are read all the same, so that the edge can be drawn and measured.
>     if (is(c, Ent::B_SPLINE_CURVE)) out.spline = spline(c);
>     done = true;
>   } else if (r != Role::Known || is(c, Ent::PCURVE) || !is(c, Ent::CURVE)) {
>     const bool pcurve = r == Role::Known && is(c, Ent::PCURVE);
>     const bool recognized = r == Role::Unsupported || pcurve;
>     diag(recognized ? Severity::Warning : Severity::Error,
>          recognized ? "step.unsupported_curve" : "step.unexpected_type", c,
>          label(c) +
>              (pcurve ? " gives the curve of " + edge_text + " only in the parameters of a surface"
>               : recognized ? " (" + std::string(what) + ") is the curve of " + edge_text
>                            : " stands where the curve of " + edge_text + " is needed"),
>          std::string(kNoCurve));
>     reported(c);
>     done = true;
>   } else if (is(c, Ent::LINE)) {
>     const Inst p = follow(c, a_.line_pnt, kNoCurve);
>     const Inst v = follow(c, a_.line_dir, kNoCurve);
>     Vec3 origin;
>     Vec3 d;
>     if (p != kNoInst && v != kNoInst) {
>       const Inst dir = is(v, Ent::VECTOR) ? follow(v, a_.vector_orientation, kNoCurve) : kNoInst;
>       if (!is(v, Ent::VECTOR)) {
>         diag(Severity::Error, "step.unexpected_type", v,
>              label(v) + " stands where the direction of a line is needed", std::string(kNoCurve));
>         reported(v);
>         unusable(c, a_.line_dir, v, kNoCurve);
>       } else if (dir == kNoInst) {
>         unusable(c, a_.line_dir, v, kNoCurve);
>       } else if (!point3(p, *ctx_, origin)) {
>         unusable(c, a_.line_pnt, p, kNoCurve);
>       } else if (!direction3(dir, d)) {
>         unusable(c, a_.line_dir, v, kNoCurve);
>       } else if (const double n = norm(d); !(n > 0.0) || !std::isfinite(n)) {
>         diag(Severity::Error, "step.invalid_geometry", c,
>              label(c) + " has a direction of length zero", std::string(kNoCurve));
>         reported(c);
>       } else {
>         out.kind = brep::CurveKind::Line;
>         out.frame.origin = origin;
>         out.frame.x = d / n;
>         out.frame.y = any_perpendicular(out.frame.x);
>         out.frame.z = cross(out.frame.x, out.frame.y);
>         use(c);
>         use(v);
>       }
>     }
>     done = true;
>   }
>   if (!done) {
>     const bool circle = is(c, Ent::CIRCLE);
>     const bool ellipse = is(c, Ent::ELLIPSE);
>     const Inst position = circle || ellipse ? follow(c, a_.conic_position, kNoCurve) : kNoInst;
>     double a = 0.0;
>     double b = 0.0;
>     const double k = ctx_->units.length_to_mm;
>     if (!circle && !ellipse) {
>       diag(Severity::Error, "step.unexpected_type", c,
>            label(c) + " stands where the curve of " + edge_text + " is needed",
>            std::string(kNoCurve));
>       reported(c);
>     } else if (position == kNoInst) {
>       // reported by follow()
>     } else if (!frame(position, *ctx_, out.frame)) {
>       unusable(c, a_.conic_position, position, kNoCurve);
>     } else if (circle ? !number(get(c, a_.circle_radius), a)
>                       : !(number(get(c, a_.semi_axis_1), a) && number(get(c, a_.semi_axis_2), b))) {
>       diag(Severity::Error, "step.invalid_instance", c, label(c) + " lacks a radius",
>            std::string(kNoCurve));
>       reported(c);
>     } else {
>       a *= k;
>       b = circle ? a : b * k;
>       if (!(a > 0.0) || !(b > 0.0) || !std::isfinite(a) || !std::isfinite(b)) {
>         diag(Severity::Error, "step.invalid_geometry", c,
>              label(c) + " has a radius that is not a positive number", std::string(kNoCurve));
>         reported(c);
>       } else {
>         out.kind = circle ? brep::CurveKind::Circle : brep::CurveKind::Ellipse;
>         out.params[0] = a;
>         if (ellipse) out.params[1] = b;
>         use(c);
>       }
>     }
>   }
>   if (!brep::is_exact(out.kind)) out.frame = Frame3{};
>   part_->model.curves.push_back(out);
>   const auto index = static_cast<std::uint32_t>(part_->model.curves.size() - 1);
>   remember(c, 'c', index);
>   return index;
> }
>
> std::uint32_t Reader::spline(Inst c) {
>   const auto missing = [&](const std::string& what) {
>     diag(Severity::Error, "step.invalid_instance", c, label(c) + " " + what, std::string(kNoData));
>     return brep::kNoIndex;
>   };
>   const auto wrong = [&](const std::string& what) {
>     diag(Severity::Error, "step.invalid_geometry", c, label(c) + " " + what, std::string(kNoData));
>     return brep::kNoIndex;
>   };
>   brep::BSplineCurve out;
>   const Value* degree_value = get(c, a_.spline_degree);
>   if (degree_value == nullptr || degree_value->kind != ValueKind::Integer) {
>     return missing("does not state its degree");
>   }
>   const std::int64_t degree = degree_value->integer;
>   if (degree < 1) return wrong("has degree " + std::to_string(degree) + ": 1 is the least");
>   if (degree > kMaxSplineDegree) {
>     diag(Severity::Warning, "step.unsupported_curve", c,
>          label(c) + " has degree " + std::to_string(degree) + ": curves are drawn up to degree " +
>              std::to_string(kMaxSplineDegree),
>          std::string(kNoData));
>     return brep::kNoIndex;
>   }
>   out.degree = static_cast<std::uint32_t>(degree);
>
>   const auto refs = list(get(c, a_.control_points_list));
>   if (refs.empty()) return missing("has no list of control points");
>   out.points.reserve(refs.size());
>   for (const Value& v : refs) {
>     if (stopped()) return brep::kNoIndex;
>     const Inst p = follow_item(c, a_.control_points_list, v, kNoData);
>     if (p == kNoInst) return brep::kNoIndex;
>     Vec3 q;
>     if (!point3(p, *ctx_, q)) {
>       unusable(c, a_.control_points_list, p, kNoData);
>       return brep::kNoIndex;
>     }
>     out.points.push_back(q);
>   }
>   const std::size_t n = out.points.size();
>   const std::string size_text =
>       std::to_string(n) + " control point(s) and degree " + std::to_string(degree);
>   if (n < out.degree + 1) return wrong("has " + size_text + ": too few points");
>
>   // The knots: stated with how often each one counts, or implied by the kind of the curve.
>   const std::size_t needed = n + out.degree + 1;
>   out.knots.reserve(needed);
>   if (is(c, Ent::B_SPLINE_CURVE_WITH_KNOTS)) {
>     const Value* mult_value = get(c, a_.knot_multiplicities);
>     const Value* knot_value = get(c, a_.spline_knots);
>     if (mult_value == nullptr || mult_value->kind != ValueKind::List || knot_value == nullptr ||
>         knot_value->kind != ValueKind::List) {
>       return missing("lacks its knots or how often each one counts");
>     }
>     const auto mults = list(mult_value);
>     const auto knots = list(knot_value);
>     if (mults.size() != knots.size()) {
>       return wrong("lists " + std::to_string(knots.size()) + " knot(s) and " +
>                    std::to_string(mults.size()) + " multiplicities");
>     }
>     for (std::size_t i = 0; i < knots.size(); ++i) {
>       double knot = 0.0;
>       if (mults[i].kind != ValueKind::Integer || !number(&knots[i], knot)) {
>         return missing("has a knot or a multiplicity that is not a number");
>       }
>       const std::int64_t mult = mults[i].integer;
>       if (mult < 1 || mult > degree + 1) {
>         return wrong("counts a knot " + std::to_string(mult) + " times: degree " +
>                      std::to_string(degree) + " allows 1 to " + std::to_string(degree + 1));
>       }
>       if (out.knots.size() + static_cast<std::size_t>(mult) > needed) {
>         return wrong("has more knots than " + size_text + " need, which is " +
>                      std::to_string(needed));
>       }
>       out.knots.insert(out.knots.end(), static_cast<std::size_t>(mult), knot);
>     }
>   } else if (is(c, Ent::BEZIER_CURVE)) {
>     // Pieces of `degree + 1` points that share their end points.
>     if ((n - 1) % out.degree != 0) {
>       return wrong("has " + size_text + ": that is not a whole number of Bezier pieces");
>     }
>     const std::size_t pieces = (n - 1) / out.degree;
>     out.knots.insert(out.knots.end(), out.degree + 1, 0.0);
>     for (std::size_t i = 1; i < pieces; ++i) {
>       out.knots.insert(out.knots.end(), out.degree, static_cast<double>(i));
>     }
>     out.knots.insert(out.knots.end(), out.degree + 1, static_cast<double>(pieces));
>   } else if (is(c, Ent::QUASI_UNIFORM_CURVE)) {
>     // It reaches its two end points, and its knots in between are evenly spaced.
>     const std::size_t spans = n - out.degree;
>     out.knots.insert(out.knots.end(), out.degree + 1, 0.0);
>     for (std::size_t i = 1; i < spans; ++i) out.knots.push_back(static_cast<double>(i));
>     out.knots.insert(out.knots.end(), out.degree + 1, static_cast<double>(spans));
>   } else if (is(c, Ent::UNIFORM_CURVE)) {
>     // Evenly spaced knots and none repeated, with the curve starting at parameter 0.
>     for (std::size_t i = 0; i < needed; ++i) {
>       out.knots.push_back(static_cast<double>(i) - static_cast<double>(out.degree));
>     }
>   } else {
>     return missing("does not say which kind of B-spline curve it is, so its knots are not known");
>   }
>   if (out.knots.size() != needed) {
>     return wrong("has " + std::to_string(out.knots.size()) + " knot(s): " + size_text + " need " +
>                  std::to_string(needed));
>   }
>   std::size_t run = 1;
>   for (std::size_t i = 0; i < needed; ++i) {
>     if (!std::isfinite(out.knots[i])) return wrong("has a knot that is not a finite number");
>     if (i == 0) continue;
>     if (out.knots[i] < out.knots[i - 1]) return wrong("has knots that decrease");
>     run = out.knots[i] == out.knots[i - 1] ? run + 1 : 1;
>     if (run > out.degree + 1) {
>       return wrong("counts a knot more than " + std::to_string(degree + 1) + " times");
>     }
>   }
>   if (!(out.knots[n] > out.knots[out.degree])) return wrong("has no range of parameters");
>
>   if (is(c, Ent::RATIONAL_B_SPLINE_CURVE)) {
>     const Value* weight_value = get(c, a_.weights_data);
>     if (weight_value == nullptr || weight_value->kind != ValueKind::List) {
>       return missing("lacks its weights");
>     }
>     const auto weights = list(weight_value);
>     if (weights.size() != n) {
>       return wrong("has " + std::to_string(weights.size()) + " weight(s) for " + std::to_string(n) +
>                    " control point(s)");
>     }
>     out.weights.reserve(n);
>     for (const Value& v : weights) {
>       double w = 0.0;
>       if (!number(&v, w)) return missing("has a weight that is not a number");
>       if (!(w > 0.0) || !std::isfinite(w)) return wrong("has a weight that is not positive");
>       out.weights.push_back(w);
>     }
>   }
>   part_->model.splines.push_back(std::move(out));
>   return static_cast<std::uint32_t>(part_->model.splines.size() - 1);
> }
>
> std::uint32_t Reader::surface(Inst face) {
>   const Inst s = follow(face, a_.face_geometry, kNoSurface);
>   if (s == kNoInst) return placeholder_surface(brep::SurfaceKind::Unsupported, kNoInst);
>   if (std::uint32_t known = 0; built(s, 's', known)) return known;
>   const std::string face_text = "face #" + std::to_string(id(face));
>   brep::Surface out;
>   out.source = src(s);
>   std::string_view what;
>   const Role r = role(s, &what);
>   const double k = ctx_->units.length_to_mm;
>   const auto invalid = [&](const char* why) {
>     diag(Severity::Error, "step.invalid_geometry", s, label(s) + why, std::string(kNoSurface));
>     reported(s);
>   };
>   if (r == Role::Deferred) {
>     out.kind = is(s, Ent::SURFACE_OF_REVOLUTION)         ? brep::SurfaceKind::Revolution
>                : is(s, Ent::SURFACE_OF_LINEAR_EXTRUSION) ? brep::SurfaceKind::Extrusion
>                                                          : brep::SurfaceKind::BSpline;
>     diag(Severity::Warning, "step.deferred_surface", s,
>          label(s) + " (" + std::string(what) + ") is the surface of " + face_text,
>          "the face is kept and is not evaluated exactly: results near it are bounds only");
>     reported(s);
>   } else if (r != Role::Known || !is(s, Ent::ELEMENTARY_SURFACE)) {
>     const bool recognized = r == Role::Unsupported;
>     diag(recognized ? Severity::Warning : Severity::Error,
>          recognized ? "step.unsupported_surface" : "step.unexpected_type", s,
>          label(s) + (recognized ? " (" + std::string(what) + ") is the surface of " + face_text
>                                 : " stands where the surface of " + face_text + " is needed"),
>          std::string(kNoSurface));
>     reported(s);
>   } else {
>     const Inst position = follow(s, a_.surface_position, kNoSurface);
>     double p0 = 0.0;
>     double p1 = 0.0;
>     if (position == kNoInst) {
>       // reported by follow()
>     } else if (!frame(position, *ctx_, out.frame)) {
>       unusable(s, a_.surface_position, position, kNoSurface);
>     } else if (is(s, Ent::PLANE)) {
>       out.kind = brep::SurfaceKind::Plane;
>     } else if (is(s, Ent::CYLINDRICAL_SURFACE) || is(s, Ent::SPHERICAL_SURFACE)) {
>       const bool cylinder = is(s, Ent::CYLINDRICAL_SURFACE);
>       if (!number(get(s, cylinder ? a_.cylinder_radius : a_.sphere_radius), p0)) {
>         invalid(" lacks a radius");
>       } else if (p0 *= k; !(p0 > 0.0) || !std::isfinite(p0)) {
>         invalid(" has a radius that is not a positive number");
>       } else {
>         out.kind = cylinder ? brep::SurfaceKind::Cylinder : brep::SurfaceKind::Sphere;
>         out.params[0] = p0;
>       }
>     } else if (is(s, Ent::CONICAL_SURFACE)) {
>       if (!number(get(s, a_.cone_radius), p0) || !number(get(s, a_.cone_semi_angle), p1)) {
>         invalid(" lacks its radius or its angle");
>       } else {
>         p0 *= k;
>         p1 *= ctx_->units.angle_to_rad;
>         if (!(p0 >= 0.0) || !std::isfinite(p0)) {
>           invalid(" has a radius that is not a number from zero upwards");
>         } else if (!(p1 > 0.0) || !(p1 < kHalfPi)) {
>           invalid(" has a half angle that is not between 0 and 90 degrees");
>         } else {
>           out.kind = brep::SurfaceKind::Cone;
>           out.params[0] = p0;
>           out.params[1] = p1;
>         }
>       }
>     } else if (is(s, Ent::TOROIDAL_SURFACE)) {
>       if (!number(get(s, a_.major_radius), p0) || !number(get(s, a_.minor_radius), p1)) {
>         invalid(" lacks one of its two radii");
>       } else {
>         p0 *= k;
>         p1 *= k;
>         if (!(p0 > 0.0) || !(p1 > 0.0) || !std::isfinite(p0) || !std::isfinite(p1)) {
>           invalid(" has a radius that is not a positive number");
>         } else if (!(p1 < p0)) {
>           diag(Severity::Warning, "step.unsupported_surface", s,
>                label(s) +
>                    " is a torus whose tube is as wide as its ring or wider, the surface of " +
>                    face_text,
>                std::string(kNoSurface));
>           reported(s);
>         } else {
>           out.kind = brep::SurfaceKind::Torus;
>           out.params[0] = p0;
>           out.params[1] = p1;
>         }
>       }
>     } else {
>       diag(Severity::Error, "step.unexpected_type", s,
>            label(s) + " stands where the surface of " + face_text + " is needed",
>            std::string(kNoSurface));
>       reported(s);
>     }
>     if (brep::is_exact(out.kind)) use(s);
>   }
>   if (!brep::is_exact(out.kind)) out.frame = Frame3{};
>   part_->model.surfaces.push_back(out);
>   const auto index = static_cast<std::uint32_t>(part_->model.surfaces.size() - 1);
>   remember(s, 's', index);
>   return index;
> }
>
> }  // namespace fg::step
> ```
<!-- context:end -->

## Connections
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[P1.6 geometry and topology into brepModel]] - `implements` [INFERRED]
- [[Readercurve()]] - `contains` [EXTRACTED]
- [[Readerdirection3()]] - `contains` [EXTRACTED]
- [[Readerframe()]] - `contains` [EXTRACTED]
- [[Readerplaceholder_curve()]] - `contains` [EXTRACTED]
- [[Readerplaceholder_surface()]] - `contains` [EXTRACTED]
- [[Readerpoint3()]] - `contains` [EXTRACTED]
- [[Readerspline()]] - `contains` [EXTRACTED]
- [[Readersurface()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[reader_impl.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Geometry_Reader