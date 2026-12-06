// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Queries on a field (docs/ARCHITECTURE.md, section 10). P2 has the first two: the probe and the
// closest point. They take the compiled program. The spatial index and the backend that make a
// query fast join it in P3.
//
// Every answer carries its status and its bound. What is not certified is said to be so, and no
// point is given that the evaluator could not stand behind.
#pragma once

#include "fieldgeom/compile/program.h"
#include "fieldgeom/core/vec.h"
#include "fieldgeom/eval/evaluator.h"

namespace fg::query {

// The field at a point: value, error bound, gradient, patch and status.
eval::Sample probe(const compile::Program& program, const Vec3& p,
                   const eval::EvalOptions& options = {});

struct Closest {
  // True where the result is certified: the witness check found the nearest surface point
  // (docs/ARCHITECTURE.md, section 6.2). The search that finds it everywhere else is not built
  // yet, so elsewhere no point is given.
  bool found = false;
  Vec3 point;                // within point_error of a nearest point of the surface
  double point_error = 0.0;  // mm
  double distance = 0.0;     // from p to the surface, mm, never negative
  double error_bound = 0.0;  // of the distance, with the meaning the status gives it
  eval::PatchId patch;       // the surface the point lies on
  eval::Status status = eval::Status::Unknown;
};
Closest closest_point(const compile::Program& program, const Vec3& p);

}  // namespace fg::query
