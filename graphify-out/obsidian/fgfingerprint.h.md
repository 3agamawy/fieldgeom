---
source_file: "apps/fg/fingerprint.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# fg/fingerprint.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/fingerprint.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/fingerprint.h) · 20 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-07 · `8a876e348` · fg fingerprint

Opening comment:

```cpp
// `fg fingerprint`: the code and the equation of every solid of a STEP file.
```

> [!abstract]- Full source (20 lines)
> ```cpp
> // `fg fingerprint`: the code and the equation of every solid of a STEP file.
> #pragma once
>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/scene.h"
>
> namespace fg::cli {
>
> // 0: done. 1: a file could not be used, or a check failed. 2: a fingerprint is not complete.
> int fingerprint(const std::vector<std::string>& args, std::string& out, std::string& err);
>
> // What the command prints for one open model, after the line with its name: a line for a design,
> // a line for every solid of an import. `checking`: with the check of --check. Returns the exit
> // code for that model alone. The service gives these lines, so the page shows what the command
> // line shows.
> int fingerprint_lines(const api::Scene& scene, bool equation, bool checking, std::string& out);
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[fgfingerprint.cpp]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[service_test.cpp]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344