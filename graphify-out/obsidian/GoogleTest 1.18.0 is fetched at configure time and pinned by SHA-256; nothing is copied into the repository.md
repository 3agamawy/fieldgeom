---
source_file: "tests/CMakeLists.txt"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L1"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[testsCMakeLists.txt|tests/CMakeLists.txt]] · [tests/CMakeLists.txt:1-12](vscode://file/C:/Users/3agamawy/fieldgeom/tests/CMakeLists.txt:1)

```cmake
# GoogleTest is fetched at configure time and pinned by archive hash. Nothing is copied into the
# repository. See docs/DECISIONS.md, T3 and T9.
include(FetchContent)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.tar.gz
  URL_HASH SHA256=6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5
  DOWNLOAD_EXTRACT_TIMESTAMP FALSE)
FetchContent_MakeAvailable(googletest)
```

Groups it belongs to:

- How the build is wired: one library, the command library, the harness library, GoogleTest and the CMake-script tests: with [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]], [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]], [[The benchmark harness is a library so that it can be unit tested]], [[Test layering which module may include which]], [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]]
<!-- context:end -->

## Connections
- [[GoogleTest 1.18.0 (BSD-3-Clause, tests only)]] - `references` [INFERRED]
- [[T3 unit tests with GoogleTest, pinned by SHA-256 and downloaded at configure time]] - `semantically_similar_to` [INFERRED]
- [[T9 dependencies are declared in CMake and pinned by content hash; nothing third-party is copied in]] - `references` [EXTRACTED]
- [[testsCMakeLists.txt]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Assembly_Representation_Mapping