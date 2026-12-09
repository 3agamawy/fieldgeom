---
source_file: "apps/service/http.h"
type: "code"
community: "Community 169"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# http.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/service/http.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/http.h) · 12 lines

Recent commits:

- 2026-12-08 · `c645b8dea` · service: the engine behind a local web interface, with jobs, probes and comparisons

Opening comment:

```cpp
// cpp-httplib (MIT), the way this project includes it.
```

> [!abstract]- Full source (12 lines)
> ```cpp
> // cpp-httplib (MIT), the way this project includes it.
> #pragma once
>
> #ifdef _WIN32
> #ifndef NOMINMAX
> #define NOMINMAX
> #endif
> #ifndef WIN32_LEAN_AND_MEAN
> #define WIN32_LEAN_AND_MEAN
> #endif
> #endif
> #include <httplib.h>
> ```
<!-- context:end -->

## Connections
- [[httplib]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[service_test.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_169