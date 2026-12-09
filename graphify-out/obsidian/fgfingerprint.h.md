---
source_file: "apps/fg/fingerprint.h"
type: "code"
community: "Community 169"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# fg/fingerprint.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/fingerprint.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/fingerprint.h) · 12 lines

Recent commits:

- 2026-12-07 · `8a876e348` · fg fingerprint

Opening comment:

```cpp
// `fg fingerprint`: the code and the equation of every solid of a STEP file.
```

> [!abstract]- Full source (12 lines)
> ```cpp
> // `fg fingerprint`: the code and the equation of every solid of a STEP file.
> #pragma once
>
> #include <string>
> #include <vector>
>
> namespace fg::cli {
>
> // 0: done. 1: a file could not be used, or a check failed. 2: a fingerprint is not complete.
> int fingerprint(const std::vector<std::string>& args, std::string& out, std::string& err);
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[fgfingerprint.cpp]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_169