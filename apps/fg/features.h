// `fg features`: what a shape is as a design.
#pragma once

#include <string>
#include <vector>

namespace fg::cli {

// Usage:
//   fg features <file> [--set <name>=<value>]... [--json]
// Lists every feature with the state it is in now (and, when it is not ok, what failed, where
// and what to do), the datums, every surface as either in a feature or unrecognised, and every
// reference counted by how it was resolved.
// Exit code 2: a feature is changed, broken or missing, or the shape has errors.
int features(const std::vector<std::string>& args, std::string& out, std::string& err);

}  // namespace fg::cli
