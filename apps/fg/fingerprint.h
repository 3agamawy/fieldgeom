// `fg fingerprint`: the code and the equation of every solid of a STEP file.
#pragma once

#include <string>
#include <vector>

#include "fieldgeom/api/scene.h"

namespace fg::cli {

// 0: done. 1: a file could not be used, or a check failed. 2: a fingerprint is not complete.
int fingerprint(const std::vector<std::string>& args, std::string& out, std::string& err);

// What the command prints for one open model, after the line with its name: a line for a design,
// a line for every solid of an import. `checking`: with the check of --check. Returns the exit
// code for that model alone. The service gives these lines, so the page shows what the command
// line shows.
int fingerprint_lines(const api::Scene& scene, bool equation, bool checking, std::string& out);

}  // namespace fg::cli
