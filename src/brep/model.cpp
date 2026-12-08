#include "fieldgeom/brep/model.h"

namespace fg::brep {

const char* to_string(SurfaceKind k) noexcept {
  switch (k) {
    case SurfaceKind::Plane:
      return "plane";
    case SurfaceKind::Cylinder:
      return "cylinder";
    case SurfaceKind::Cone:
      return "cone";
    case SurfaceKind::Sphere:
      return "sphere";
    case SurfaceKind::Torus:
      return "torus";
    case SurfaceKind::BSpline:
      return "b_spline";
    case SurfaceKind::Revolution:
      return "revolution";
    case SurfaceKind::Extrusion:
      return "extrusion";
    case SurfaceKind::Unsupported:
      return "unsupported";
  }
  return "unknown";
}

const char* to_string(CurveKind k) noexcept {
  switch (k) {
    case CurveKind::Line:
      return "line";
    case CurveKind::Circle:
      return "circle";
    case CurveKind::Ellipse:
      return "ellipse";
    case CurveKind::BSpline:
      return "b_spline";
    case CurveKind::Unsupported:
      return "unsupported";
    case CurveKind::Hyperbola:
      return "hyperbola";
    case CurveKind::Parabola:
      return "parabola";
  }
  return "unknown";
}

bool is_freeform(const Model& m, const Surface& s) noexcept {
  constexpr std::uint32_t most = kMaxSurfaceDegree;
  if (s.kind == SurfaceKind::BSpline) {
    if (s.spline >= m.spline_surfaces.size()) return false;
    const BSplineSurface& b = m.spline_surfaces[s.spline];
    return b.degree_u >= 1 && b.degree_u <= most && b.degree_v >= 1 && b.degree_v <= most;
  }
  if (s.kind != SurfaceKind::Revolution && s.kind != SurfaceKind::Extrusion) return false;
  if (s.curve >= m.curves.size()) return false;
  const Curve& c = m.curves[s.curve];
  if (is_exact(c.kind)) return true;
  if (c.kind != CurveKind::BSpline || c.spline >= m.splines.size()) return false;
  const std::uint32_t degree = m.splines[c.spline].degree;
  return degree >= 1 && degree <= most;
}

bool is_exact(const Model& m, const Face& f) noexcept {
  if (!f.complete || f.surface >= m.surfaces.size()) return false;
  const Surface& s = m.surfaces[f.surface];
  if (!is_exact(s.kind) && !is_freeform(m, s)) return false;
  for (const Loop& loop : f.loops) {
    for (const CoEdge& ce : loop.coedges) {
      if (ce.edge >= m.edges.size()) return false;
      const Edge& e = m.edges[ce.edge];
      if (e.curve >= m.curves.size()) return false;
      const Curve& c = m.curves[e.curve];
      if (is_conic(c.kind)) continue;
      // A B-spline curve is evaluated when its numbers were read and its degree is in range.
      if (c.kind != CurveKind::BSpline || c.spline >= m.splines.size()) return false;
      const std::uint32_t degree = m.splines[c.spline].degree;
      if (degree < 1 || degree > kMaxCurveDegree) return false;
    }
  }
  return true;
}

}  // namespace fg::brep
