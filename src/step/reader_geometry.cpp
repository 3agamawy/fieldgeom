// Points, directions, placements, curves and surfaces.
#include <cmath>

#include "reader_impl.h"

namespace fg::step {
namespace {

constexpr double kHalfPi = 1.5707963267948966192313216916398;
constexpr std::string_view kBelow = "what refers to it cannot be used";
constexpr std::string_view kNoCurve =
    "the edge is kept without its curve: results near it are bounds only";
constexpr std::string_view kNoSurface =
    "the face is kept without its surface: results near it are bounds only";

}  // namespace

bool Reader::point3(Inst p, const Context& c, Vec3& out) {
  if (!is(p, Ent::CARTESIAN_POINT)) {
    diag(Severity::Error, "step.unexpected_type", p, label(p) + " stands where a point is needed",
         std::string(kBelow));
    reported(p);
    return false;
  }
  const auto coords = list(get(p, a_.coordinates));
  double v[3] = {0.0, 0.0, 0.0};
  if (coords.size() != 3 || !number(&coords[0], v[0]) || !number(&coords[1], v[1]) ||
      !number(&coords[2], v[2])) {
    diag(Severity::Error, "step.invalid_instance", p, label(p) + " does not have three coordinates",
         std::string(kBelow));
    reported(p);
    return false;
  }
  const double k = c.units.length_to_mm;
  out = {v[0] * k, v[1] * k, v[2] * k};
  if (!is_finite(out)) {
    diag(Severity::Error, "step.invalid_geometry", p,
         label(p) + " lies too far away to be a number in millimetres", std::string(kBelow));
    reported(p);
    return false;
  }
  use(p);
  return true;
}

bool Reader::direction3(Inst d, Vec3& out) {
  if (!is(d, Ent::DIRECTION)) {
    diag(Severity::Error, "step.unexpected_type", d,
         label(d) + " stands where a direction is needed", std::string(kBelow));
    reported(d);
    return false;
  }
  const auto ratios = list(get(d, a_.direction_ratios));
  double v[3] = {0.0, 0.0, 0.0};
  if (ratios.size() != 3 || !number(&ratios[0], v[0]) || !number(&ratios[1], v[1]) ||
      !number(&ratios[2], v[2])) {
    diag(Severity::Error, "step.invalid_instance", d, label(d) + " does not have three components",
         std::string(kBelow));
    reported(d);
    return false;
  }
  out = {v[0], v[1], v[2]};
  use(d);
  return true;
}

// An AXIS2_PLACEMENT_3D as a frame. The axis defaults to z. The reference direction defaults to
// x, or to y when the axis runs along x, and need not be perpendicular to the axis.
bool Reader::frame(Inst placement, const Context& c, Frame3& out) {
  if (!is(placement, Ent::AXIS2_PLACEMENT_3D)) {
    diag(Severity::Error, "step.unexpected_type", placement,
         label(placement) + " stands where a placement in space is needed", std::string(kBelow));
    reported(placement);
    return false;
  }
  const Inst location = follow(placement, a_.location, kBelow);
  const Inst axis = follow_optional(placement, a_.axis, kBelow);
  const Inst ref = follow_optional(placement, a_.ref_direction, kBelow);
  if (location == kNoInst || axis == kFailed || ref == kFailed) return false;
  Vec3 origin;
  Vec3 z{0.0, 0.0, 1.0};
  Vec3 x{1.0, 0.0, 0.0};
  if (!point3(location, c, origin)) {
    unusable(placement, a_.location, location, kBelow);
    return false;
  }
  if (axis != kNoInst && !direction3(axis, z)) {
    unusable(placement, a_.axis, axis, kBelow);
    return false;
  }
  if (ref != kNoInst) {
    if (!direction3(ref, x)) {
      unusable(placement, a_.ref_direction, ref, kBelow);
      return false;
    }
  } else if (std::fabs(z.y) <= 1e-12 * std::fabs(z.x) && std::fabs(z.z) <= 1e-12 * std::fabs(z.x)) {
    x = {0.0, 1.0, 0.0};
  }
  double skew = 0.0;
  if (!make_frame(origin, z, x, out, skew)) {
    diag(
        Severity::Error, "step.invalid_geometry", placement,
        label(placement) + ": its axis or its reference direction is zero, or the two are parallel",
        std::string(kBelow));
    reported(placement);
    return false;
  }
  use(placement);
  return true;
}

std::uint32_t Reader::placeholder_curve(brep::CurveKind kind, Inst source) {
  brep::Curve c;
  c.kind = kind;
  if (source != kNoInst) c.source = src(source);
  part_->model.curves.push_back(c);
  return static_cast<std::uint32_t>(part_->model.curves.size() - 1);
}

std::uint32_t Reader::placeholder_surface(brep::SurfaceKind kind, Inst source) {
  brep::Surface s;
  s.kind = kind;
  if (source != kNoInst) s.source = src(source);
  part_->model.surfaces.push_back(s);
  return static_cast<std::uint32_t>(part_->model.surfaces.size() - 1);
}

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
  if (built_stamp_[c] == stamp_) return built_[c];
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
    const bool circle = is(c, Ent::CIRCLE);
    const bool ellipse = is(c, Ent::ELLIPSE);
    const Inst position = circle || ellipse ? follow(c, a_.conic_position, kNoCurve) : kNoInst;
    double a = 0.0;
    double b = 0.0;
    const double k = ctx_->units.length_to_mm;
    if (!circle && !ellipse) {
      diag(Severity::Error, "step.unexpected_type", c,
           label(c) + " stands where the curve of " + edge_text + " is needed",
           std::string(kNoCurve));
      reported(c);
    } else if (position == kNoInst) {
      // reported by follow()
    } else if (!frame(position, *ctx_, out.frame)) {
      unusable(c, a_.conic_position, position, kNoCurve);
    } else if (circle ? !number(get(c, a_.circle_radius), a)
                      : !(number(get(c, a_.semi_axis_1), a) && number(get(c, a_.semi_axis_2), b))) {
      diag(Severity::Error, "step.invalid_instance", c, label(c) + " lacks a radius",
           std::string(kNoCurve));
      reported(c);
    } else {
      a *= k;
      b = circle ? a : b * k;
      if (!(a > 0.0) || !(b > 0.0) || !std::isfinite(a) || !std::isfinite(b)) {
        diag(Severity::Error, "step.invalid_geometry", c,
             label(c) + " has a radius that is not a positive number", std::string(kNoCurve));
        reported(c);
      } else {
        out.kind = circle ? brep::CurveKind::Circle : brep::CurveKind::Ellipse;
        out.params[0] = a;
        if (ellipse) out.params[1] = b;
        use(c);
      }
    }
  }
  if (!brep::is_exact(out.kind)) out.frame = Frame3{};
  part_->model.curves.push_back(out);
  const auto index = static_cast<std::uint32_t>(part_->model.curves.size() - 1);
  built_[c] = index;
  built_stamp_[c] = stamp_;
  return index;
}

std::uint32_t Reader::surface(Inst face) {
  const Inst s = follow(face, a_.face_geometry, kNoSurface);
  if (s == kNoInst) return placeholder_surface(brep::SurfaceKind::Unsupported, kNoInst);
  if (built_stamp_[s] == stamp_) return built_[s];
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
    diag(Severity::Warning, "step.deferred_surface", s,
         label(s) + " (" + std::string(what) + ") is the surface of " + face_text,
         "the face is kept and is not evaluated exactly: results near it are bounds only");
    reported(s);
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
        if (!(p0 > 0.0) || !(p1 > 0.0) || !std::isfinite(p0) || !std::isfinite(p1)) {
          invalid(" has a radius that is not a positive number");
        } else if (!(p1 < p0)) {
          diag(Severity::Warning, "step.unsupported_surface", s,
               label(s) +
                   " is a torus whose tube is as wide as its ring or wider, the surface of " +
                   face_text,
               std::string(kNoSurface));
          reported(s);
        } else {
          out.kind = brep::SurfaceKind::Torus;
          out.params[0] = p0;
          out.params[1] = p1;
        }
      }
    } else {
      diag(Severity::Error, "step.unexpected_type", s,
           label(s) + " stands where the surface of " + face_text + " is needed",
           std::string(kNoSurface));
      reported(s);
    }
    if (brep::is_exact(out.kind)) use(s);
  }
  if (!brep::is_exact(out.kind)) out.frame = Frame3{};
  part_->model.surfaces.push_back(out);
  const auto index = static_cast<std::uint32_t>(part_->model.surfaces.size() - 1);
  built_[s] = index;
  built_stamp_[s] = stamp_;
  return index;
}

}  // namespace fg::step
