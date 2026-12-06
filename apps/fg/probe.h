// `fg probe`: the field of a model at given points.
#pragma once

#include <string>
#include <vector>

namespace fg::cli {

// Usage:
//   fg probe <file> <x> <y> <z> [--json]
//   fg probe <file> --points <file> [--json]
// Coordinates are in millimetres, in the model's own frame. A points file holds one point per
// line: three numbers separated by spaces, tabs, commas or semicolons. Empty lines and lines
// that begin with '#' are skipped.
int probe(const std::vector<std::string>& args, std::string& out, std::string& err);

}  // namespace fg::cli
