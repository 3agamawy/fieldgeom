---
source_file: "src/version.cpp"
type: "code"
community: "Library Sources and Version"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Library_Sources_and_Version
---

# version.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/version.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/version.cpp) · 9 lines

Recent commits:

- 2026-12-03 · `f643d8e` · Build M0: CMake skeleton, test runner and empty benchmark harness

> [!abstract]- Full source (9 lines)
> ```cpp
> #include "fieldgeom/version.h"
>
> namespace fg {
>
> Version version() noexcept { return Version{FG_VERSION_MAJOR, FG_VERSION_MINOR, FG_VERSION_PATCH}; }
>
> const char* version_string() noexcept { return FG_VERSION_STRING; }
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[Project version 0.0.1, passed to the library as definitions]] - `references` [INFERRED]
- [[version()]] - `contains` [EXTRACTED]
- [[version.h]] - `imports` [EXTRACTED]
- [[version_string()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Library_Sources_and_Version