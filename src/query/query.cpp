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

}  // namespace fg::query
