---
source_file: "tests/CMakeLists.txt"
type: "concept"
community: "Web Stack Licences"
location: "L62"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# GoogleTest cases are discovered by CTest and labelled unit

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[testsCMakeLists.txt|tests/CMakeLists.txt]] · [tests/CMakeLists.txt:62-72](vscode://file/C:/Users/3agamawy/fieldgeom/tests/CMakeLists.txt:62)

```cmake
  add_test(
    NAME fg_inspect_${model}
    COMMAND
      ${CMAKE_COMMAND} -DFG=$<TARGET_FILE:fg> -DMODEL=${CMAKE_CURRENT_SOURCE_DIR}/data/step/${model}.stp
      -DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/data/step/reports/${model}.stp.json -DCODE=${code} -P
      ${PROJECT_SOURCE_DIR}/tools/check_inspect.cmake)
  set_tests_properties(fg_inspect_${model} PROPERTIES LABELS unit)
endforeach()

include(GoogleTest)
gtest_discover_tests(fg_tests PROPERTIES LABELS unit DISCOVERY_TIMEOUT 60)
```
<!-- context:end -->

## Connections
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - `references` [INFERRED]
- [[testsCMakeLists.txt]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Web_Stack_Licences