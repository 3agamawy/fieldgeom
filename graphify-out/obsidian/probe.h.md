---
source_file: "apps/fg/probe.h"
type: "code"
community: "Assembly Reader"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# probe.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/probe.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.h) · 17 lines

Recent commits:

- 2026-12-05 · `bd4f6beb` · fg probe: the signed distance to a model at a point, or at a file of points

Opening comment:

```cpp
// `fg probe`: the field of a model at given points.
```

> [!abstract]- Full source (17 lines)
> ```cpp
> // `fg probe`: the field of a model at given points.
> #pragma once
>
> #include <string>
> #include <vector>
>
> namespace fg::cli {
>
> // Usage:
> //   fg probe <file> <x> <y> <z> [--json]
> //   fg probe <file> --points <file> [--json]
> // Coordinates are in millimetres, in the model's own frame. A points file holds one point per
> // line: three numbers separated by spaces, tabs, commas or semicolons. Empty lines and lines
> // that begin with '#' are skipped.
> int probe(const std::vector<std::string>& args, std::string& out, std::string& err);
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[probe.cpp]] - `imports` [EXTRACTED]
- [[string_64]] - `imports` [EXTRACTED]
- [[vector_66]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader