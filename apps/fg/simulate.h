// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// `fg simulate`: motions of a tool around a part and its fixture.
#pragma once

#include <string>
#include <vector>

namespace fg::cli {

// Exit codes: 0 every motion is clear, 1 wrong input, 2 the engine could not do it, 3 not all
// clear.
int simulate(const std::vector<std::string>& args, std::string& out, std::string& err);

}  // namespace fg::cli
