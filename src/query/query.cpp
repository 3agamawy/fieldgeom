#include "fieldgeom/query/query.h"

#include <cmath>

#include "fieldgeom/core/ivec.h"

namespace fg::query {

eval::Sample probe(const compile::Program& program, const Vec3& p,
                   const eval::EvalOptions& options) {
  return eval::evaluate(program, p, options).sample;
}

Closest closest_point(const compile::Program& program, const Vec3& p) {
  const eval::Detail d = eval::evaluate(program, p);
  Closest out;
  out.distance = std::abs(d.sample.value);
  out.error_bound = d.sample.error_bound;
  out.patch = d.sample.patch;
  out.status = d.sample.status;
  if (d.sample.status == eval::Status::Certified && d.has_closest) {
    out.found = true;
    out.point = d.closest.mid();
    out.point_error = rad(d.closest);
  }
  return out;
}

std::vector<Vec3> slice_points(const SliceRequest& r) {
  std::vector<Vec3> out;
  if (r.nx < 2 || r.ny < 2) return out;
  out.reserve(std::size_t{r.nx} * r.ny);
  for (std::uint32_t j = 0; j < r.ny; ++j) {
    const double y = -0.5 * r.height + j * (r.height / (r.ny - 1));
    for (std::uint32_t i = 0; i < r.nx; ++i) {
      const double x = -0.5 * r.width + i * (r.width / (r.nx - 1));
      out.push_back(r.plane.origin + x * r.plane.x + y * r.plane.y);
    }
  }
  return out;
}

void slice(const compile::Program& program, const SliceRequest& request,
           std::span<eval::Sample> out) {
  const std::vector<Vec3> points = slice_points(request);
  for (std::size_t k = 0; k < points.size() && k < out.size(); ++k) {
    out[k] = probe(program, points[k]);
  }
}

}  // namespace fg::query
