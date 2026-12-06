---
source_file: "apps/fg/main.cpp"
type: "code"
community: "Reader and CLI Tests"
location: "L13"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Reader_and_CLI_Tests
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgmain.cpp]] · [apps/fg/main.cpp:13](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/main.cpp:13)

```cpp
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
```
<!-- context:end -->

## Connections
- [[fgmain.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Reader_and_CLI_Tests