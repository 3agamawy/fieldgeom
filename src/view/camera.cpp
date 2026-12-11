// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
#include "fieldgeom/view/camera.h"

#include <cmath>

namespace fg::view {

namespace {

struct Axes {
  Vec3 forward;
  Vec3 right;
  Vec3 up;
  bool ok = false;
};

Axes axes(const Camera& c) {
  Axes a;
  const Vec3 look = c.target - c.eye;
  const double far = norm(look);
  if (!(far > 0.0) || !std::isfinite(far)) return a;
  a.forward = look / far;
  const Vec3 side = cross(a.forward, c.up);
  const double wide = norm(side);
  if (!(wide > 1e-12 * (1.0 + norm(c.up))) || !std::isfinite(wide)) return a;
  a.right = side / wide;
  a.up = cross(a.right, a.forward);
  a.ok = true;
  return a;
}

}  // namespace

bool valid(const Camera& camera) {
  return camera.width > 0 && camera.rows > 0 && camera.height > 0.0 &&
         std::isfinite(camera.height) && is_finite(camera.eye) && axes(camera).ok;
}

Ray ray(const Camera& camera, double column, double row) {
  const Axes a = axes(camera);
  const double tall = camera.height;
  const double wide = tall * static_cast<double>(camera.width) / static_cast<double>(camera.rows);
  const double u = (column / static_cast<double>(camera.width) - 0.5) * wide;
  const double v = (0.5 - row / static_cast<double>(camera.rows)) * tall;
  if (!camera.perspective) {
    return {camera.eye + u * a.right + v * a.up, a.forward};
  }
  const Vec3 way = a.forward + u * a.right + v * a.up;
  return {camera.eye, way / norm(way)};
}

}  // namespace fg::view
