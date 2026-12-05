---
source_file: "tests/CMakeLists.txt"
type: "concept"
community: "Inspect Report Contract"
location: "L47"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Inspect_Report_Contract
---

# fg inspect run as a user starts it on four test models: the output equals the stored report byte for byte and the exit code says whether there are errors

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[testsCMakeLists.txt|tests/CMakeLists.txt]] · [tests/CMakeLists.txt:47-50](vscode://file/C:/Users/3agamawy/fieldgeom/tests/CMakeLists.txt:47)

```cmake
# Module layering: which module may include which (docs/ARCHITECTURE.md, section 2).
add_test(NAME layering COMMAND ${CMAKE_COMMAND} -DFG_ROOT=${PROJECT_SOURCE_DIR} -P
                               ${PROJECT_SOURCE_DIR}/tools/check_layering.cmake)
set_tests_properties(layering PROPERTIES LABELS unit)
```

Groups it belongs to:

- How the build is wired: one library, the command library, the harness library, GoogleTest and the CMake-script tests: with [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]], [[The commands of fg are a library (cli, view and the embedded page), so the tests can run them; both are clients of the facade]], [[The benchmark harness is a library so that it can be unit tested]], [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]], [[Test layering which module may include which]]
<!-- context:end -->

## Connections
- [[P1 criterion 9 fg inspect --json equals the stored report]] - `semantically_similar_to` [INFERRED]
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - `references` [INFERRED]
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - `references` [INFERRED]
- [[fgmain.cpp]] - `references` [INFERRED]
- [[testsCMakeLists.txt]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Inspect_Report_Contract