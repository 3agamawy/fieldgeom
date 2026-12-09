// `fg probe`: the field of a model at given points.
#pragma once

#include <optional>
#include <string>
#include <vector>

#include "fieldgeom/api/scene.h"
#include "fieldgeom/core/json.h"
#include "fieldgeom/eval/evaluator.h"
#include "fieldgeom/query/query.h"

namespace fg::cli {

// Usage:
//   fg probe <file> <x> <y> <z> [--json]
//   fg probe <file> --points <file> [--json]
// Coordinates are in millimetres, in the model's own frame. A points file holds one point per
// line: three numbers separated by spaces, tabs, commas or semicolons. Empty lines and lines
// that begin with '#' are skipped.
int probe(const std::vector<std::string>& args, std::string& out, std::string& err);

// One answer as an object: the numbers with every bit, and the face in the words of the file.
void sample_json(const api::Scene& scene, const Vec3& p, const eval::Sample& s,
                 const std::optional<query::Closest>& closest, JsonWriter& w);

}  // namespace fg::cli
