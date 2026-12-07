// `fg fingerprint`: the code and the equation of every solid of a STEP file.
#pragma once

#include <string>
#include <vector>

namespace fg::cli {

// 0: done. 1: a file could not be used, or a check failed. 2: a fingerprint is not complete.
int fingerprint(const std::vector<std::string>& args, std::string& out, std::string& err);

}  // namespace fg::cli
