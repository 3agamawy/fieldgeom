#include "fieldgeom/core/vec.h"

#include <algorithm>
#include <cmath>
#include <iterator>

namespace fg {

Vec3 any_perpendicular(Vec3 d) {
  const double ax = std::fabs(d.x);
  const double ay = std::fabs(d.y);
  const double az = std::fabs(d.z);
  // Cross with the coordinate axis that d is least aligned with.
  Vec3 e{1.0, 0.0, 0.0};
  if (ay < ax && ay <= az) {
    e = {0.0, 1.0, 0.0};
  } else if (az < ax && az < ay) {
    e = {0.0, 0.0, 1.0};
  }
  const Vec3 c = cross(d, e);
  const double n = norm(c);
  if (!(n > 0.0) || !std::isfinite(n)) return {1.0, 0.0, 0.0};
  return c / n;
}

bool make_frame(Vec3 origin, Vec3 axis, Vec3 ref, Frame3& out, double& skew) {
  if (!is_finite(origin) || !is_finite(axis) || !is_finite(ref)) return false;
  const double na = norm(axis);
  const double nr = norm(ref);
  if (!(na > 0.0) || !(nr > 0.0) || !std::isfinite(na) || !std::isfinite(nr)) return false;
  const Vec3 z = axis / na;
  const Vec3 r = ref / nr;
  const double c = dot(z, r);
  const Vec3 xr = r - c * z;
  const double nx = norm(xr);
  // Parallel within rounding: there is no x direction to keep.
  if (!(nx > 1e-12)) return false;
  const Vec3 x = xr / nx;
  out = {origin, x, cross(z, x), z};
  skew = std::fabs(c);
  return true;
}

double orthonormality_error(const Frame3& f) {
  const double e[] = {std::fabs(norm(f.x) - 1.0), std::fabs(norm(f.y) - 1.0),
                      std::fabs(norm(f.z) - 1.0), std::fabs(dot(f.x, f.y)),
                      std::fabs(dot(f.y, f.z)),   std::fabs(dot(f.z, f.x))};
  return *std::max_element(std::begin(e), std::end(e));
}

}  // namespace fg
