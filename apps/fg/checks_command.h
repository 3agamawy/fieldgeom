// `fg dfm` and `fg mesh`: questions about making a part, and its surface as triangles that know
// their faces (docs/specs/PHASE_1_5.md, #11 and #12).
#pragma once

#include <string>
#include <vector>

namespace fg::cli {

// Usage:
//   fg dfm <file> walls --under <mm>
//   fg dfm <file> corners --tool-radius <mm> [--way <x> <y> <z>]
//   fg dfm <file> reach [--way <x> <y> <z>] [--against <file>]
//   fg dfm <file> clearance --against <file> [--tolerance <mm>]
// The answer with --json is the engine's own (fieldgeom/api/checks.h), the same text the
// service gives.
// Exit code 0: answered. 1: it could not be asked. 2: answered, and something was found (a thin
// wall, a corner no tool fits, a face that is not reached, bodies that touch or cut).
int dfm(const std::vector<std::string>& args, std::string& out, std::string& err);

// Usage:
//   fg require <file> <requirements> [--body <name>=<file>]... [--json]
// Every requirement of a requirements file answered for the model: yes, no or cannot say
// (docs/specs/STEP_34.md). The answer with --json is the engine's own
// (fieldgeom/api/requirements.h), the same bytes Python and the service give.
// Exit code 0: every requirement is answered yes. 1: it could not be asked. 2: one of them is
// not answered yes.
int require(const std::vector<std::string>& args, std::string& out, std::string& err);

// Usage:
//   fg mesh <file> --out <file.stl> [--cell <mm>]
// Writes the surface as a binary STL whose corners lie on the edges and corners of the part, and
// beside it <file.stl>.records with the 64-bit record of the face of every triangle, one a line.
int mesh(const std::vector<std::string>& args, std::string& out, std::string& err);

}  // namespace fg::cli
