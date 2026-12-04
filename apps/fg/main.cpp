// The `fg` command-line tool: see cli.h.
#include <cstdio>
#include <string>
#include <vector>

#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

#include "cli.h"

int main(int argc, char** argv) {
#ifdef _WIN32
  // Reports are the same bytes on every platform: no translation of line ends.
  _setmode(_fileno(stdout), _O_BINARY);
#endif
  std::vector<std::string> args;
  for (int i = 1; i < argc; ++i) args.emplace_back(argv[i]);
  std::string out;
  std::string err;
  const int code = fg::cli::run(args, out, err);
  std::fwrite(out.data(), 1, out.size(), stdout);
  std::fwrite(err.data(), 1, err.size(), stderr);
  return code;
}
