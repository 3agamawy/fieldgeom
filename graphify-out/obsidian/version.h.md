---
source_file: "include/fieldgeom/version.h"
type: "code"
community: "Library Sources and Version"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Library_Sources_and_Version
---

# version.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/version.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/version.h) · 19 lines

Recent commits:

- 2026-12-03 · `f643d8e` · Build M0: CMake skeleton, test runner and empty benchmark harness

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Library version. The numbers come from the project() call in the top-level CMakeLists.txt.
```

> [!abstract]- Full source (19 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Library version. The numbers come from the project() call in the top-level CMakeLists.txt.
> #pragma once
>
> namespace fg {
>
> struct Version {
>   int major_version;
>   int minor_version;
>   int patch_version;
> };
>
> Version version() noexcept;
>
> // "major.minor.patch". The pointer is valid for the life of the program.
> const char* version_string() noexcept;
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[Project version 0.0.1, passed to the library as definitions]] - `references` [INFERRED]
- [[Version]] - `contains` [EXTRACTED]
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[harness.cpp]] - `imports` [EXTRACTED]
- [[smoke_test.cpp]] - `imports` [EXTRACTED]
- [[version.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Library_Sources_and_Version