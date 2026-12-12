---
source_file: "apps/fg/checks_command.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# checks_command.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/checks_command.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/checks_command.h) · 27 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// `fg dfm` and `fg mesh`: questions about making a part, and its surface as triangles that know
// their faces (docs/specs/PHASE_1_5.md, #11 and #12).
```

> [!abstract]- Full source (27 lines)
> ```cpp
> // `fg dfm` and `fg mesh`: questions about making a part, and its surface as triangles that know
> // their faces (docs/specs/PHASE_1_5.md, #11 and #12).
> #pragma once
>
> #include <string>
> #include <vector>
>
> namespace fg::cli {
>
> // Usage:
> //   fg dfm <file> walls --under <mm>
> //   fg dfm <file> corners --tool-radius <mm> [--way <x> <y> <z>]
> //   fg dfm <file> reach [--way <x> <y> <z>] [--against <file>]
> //   fg dfm <file> clearance --against <file> [--tolerance <mm>]
> // The answer with --json is the engine's own (fieldgeom/api/checks.h), the same text the
> // service gives.
> // Exit code 0: answered. 1: it could not be asked. 2: answered, and something was found (a thin
> // wall, a corner no tool fits, a face that is not reached, bodies that touch or cut).
> int dfm(const std::vector<std::string>& args, std::string& out, std::string& err);
>
> // Usage:
> //   fg mesh <file> --out <file.stl> [--cell <mm>]
> // Writes the surface as a binary STL whose corners lie on the edges and corners of the part, and
> // beside it <file.stl>.records with the 64-bit record of the face of every triangle, one a line.
> int mesh(const std::vector<std::string>& args, std::string& out, std::string& err);
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[fgchecks.cpp]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344