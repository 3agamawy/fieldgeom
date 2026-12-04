// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The `fg` command-line tool. A client of the engine facade (fieldgeom/api/engine.h): it reads
// models through import jobs and nothing else.
//
//   fg inspect <file> [--json]        what is in a model file
//   fg view <file>... [--out <dir>]   one web page per model, by default under out/view
//   fg version | fg help
#pragma once

#include <string>
#include <vector>

namespace fg::cli {

// Runs one command. `args` are the words after the program's name. What the command prints goes
// to `out` and what it has to say about a failure to `err`. Returns the exit code:
//   0  done
//   1  it could not be done: wrong usage, or a file that cannot be read
//   2  done, and a model that was read has errors
int run(const std::vector<std::string>& args, std::string& out, std::string& err);

}  // namespace fg::cli
