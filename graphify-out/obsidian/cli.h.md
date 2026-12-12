---
source_file: "apps/fg/cli.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# cli.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/cli.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.h) · 23 lines

Recent commits:

- 2026-12-03 · `1f4a21ed9` · P1: inspection report, engine facade, fg inspect and fg view

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The `fg` command-line tool. A client of the engine facade (fieldgeom/api/engine.h): it reads
// models through import jobs and nothing else.
//
//   fg inspect <file> [--json]        what is in a model file
//   fg view <file>... [--out <dir>]   one web page per model, by default under out/view
//   fg version | fg help
```

> [!abstract]- Full source (23 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The `fg` command-line tool. A client of the engine facade (fieldgeom/api/engine.h): it reads
> // models through import jobs and nothing else.
> //
> //   fg inspect <file> [--json]        what is in a model file
> //   fg view <file>... [--out <dir>]   one web page per model, by default under out/view
> //   fg version | fg help
> #pragma once
>
> #include <string>
> #include <vector>
>
> namespace fg::cli {
>
> // Runs one command. `args` are the words after the program's name. What the command prints goes
> // to `out` and what it has to say about a failure to `err`. Returns the exit code:
> //   0  done
> //   1  it could not be done: wrong usage, or a file that cannot be read
> //   2  done, and a model that was read has errors
> int run(const std::vector<std::string>& args, std::string& out, std::string& err);
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[cli_test.cpp]] - `imports` [EXTRACTED]
- [[fgmain.cpp]] - `imports` [EXTRACTED]
- [[report_test.cpp]] - `imports` [EXTRACTED]
- [[service_test.cpp]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344