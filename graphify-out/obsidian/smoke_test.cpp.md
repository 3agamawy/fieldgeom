---
source_file: "tests/smoke_test.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# smoke_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/smoke_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/smoke_test.cpp) · 14 lines

Recent commits:

- 2026-12-03 · `f643d8ee` · Build M0: CMake skeleton, test runner and empty benchmark harness

Opening comment:

```cpp
// M0 smoke test: the library links and reports the version set in CMake.
```

> [!abstract]- Full source (14 lines)
> ```cpp
> // M0 smoke test: the library links and reports the version set in CMake.
> #include <string>
>
> #include <gtest/gtest.h>
>
> #include "fieldgeom/version.h"
>
> TEST(Smoke, VersionMatchesBuild) {
>   const fg::Version v = fg::version();
>   EXPECT_EQ(v.major_version, FG_EXPECTED_VERSION_MAJOR);
>   EXPECT_EQ(v.minor_version, FG_EXPECTED_VERSION_MINOR);
>   EXPECT_EQ(v.patch_version, FG_EXPECTED_VERSION_PATCH);
>   EXPECT_EQ(std::string(fg::version_string()), FG_EXPECTED_VERSION_STRING);
> }
> ```
<!-- context:end -->

## Connections
- [[M0 pass criteria a clean build and passing tests on both presets, an empty benchmark document, the format check]] - `implements` [INFERRED]
- [[TEST()_16]] - `contains` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - `references` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[string_67]] - `imports` [EXTRACTED]
- [[version.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission