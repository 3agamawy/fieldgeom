---
source_file: "apps/fg/main.cpp"
type: "code"
community: "Reader and CLI Tests"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Reader_and_CLI_Tests
---

# fg/main.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/main.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/main.cpp) · 26 lines

Recent commits:

- 2026-12-03 · `1f4a21e` · P1: inspection report, engine facade, fg inspect and fg view

Opening comment:

```cpp
// The `fg` command-line tool: see cli.h.
```

> [!abstract]- Full source (26 lines)
> ```cpp
> // The `fg` command-line tool: see cli.h.
> #include <cstdio>
> #include <string>
> #include <vector>
>
> #ifdef _WIN32
> #include <fcntl.h>
> #include <io.h>
> #endif
>
> #include "cli.h"
>
> int main(int argc, char** argv) {
> #ifdef _WIN32
>   // Reports are the same bytes on every platform: no translation of line ends.
>   _setmode(_fileno(stdout), _O_BINARY);
> #endif
>   std::vector<std::string> args;
>   for (int i = 1; i < argc; ++i) args.emplace_back(argv[i]);
>   std::string out;
>   std::string err;
>   const int code = fg::cli::run(args, out, err);
>   std::fwrite(out.data(), 1, out.size(), stdout);
>   std::fwrite(err.data(), 1, err.size(), stderr);
>   return code;
> }
> ```
<!-- context:end -->

## Connections
- [[Client cli (fg executable, P1)]] - `implements` [INFERRED]
- [[The executable fg, from main.cpp, linked to the command library]] - `references` [EXTRACTED]
- [[Trying it fg inspect and fg view on a generated test model; exit codes 0, 2 and 1]] - `references` [INFERRED]
- [[cli.h]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[fcntl]] - `imports` [EXTRACTED]
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - `references` [INFERRED]
- [[io]] - `imports` [EXTRACTED]
- [[main()]] - `contains` [EXTRACTED]
- [[string_39]] - `imports` [EXTRACTED]
- [[vector_42]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Reader_and_CLI_Tests