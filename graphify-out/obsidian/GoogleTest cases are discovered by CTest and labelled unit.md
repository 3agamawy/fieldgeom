---
source_file: "tests/CMakeLists.txt"
type: "concept"
community: "Community 43"
location: "L66"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_43
---

# GoogleTest cases are discovered by CTest and labelled unit

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[testsCMakeLists.txt|tests/CMakeLists.txt]] · [tests/CMakeLists.txt:65-78](vscode://file/C:/Users/3agamawy/fieldgeom/tests/CMakeLists.txt:65)

```cmake
# The tool itself, as a user starts it: what `fg inspect --json` prints is the stored report,
# byte for byte, and its exit code says whether the model has errors.
foreach(case "box:0" "assembly_nauo:0" "box_bspline:0" "box_missing_face:2")
  string(REPLACE ":" ";" case "${case}")
  list(GET case 0 model)
  list(GET case 1 code)
  add_test(
    NAME fg_inspect_${model}
    COMMAND
      ${CMAKE_COMMAND} -DFG=$<TARGET_FILE:fg> -DMODEL=${CMAKE_CURRENT_SOURCE_DIR}/data/step/${model}.stp
      -DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/data/step/reports/${model}.stp.json -DCODE=${code} -P
      ${PROJECT_SOURCE_DIR}/tools/check_inspect.cmake)
  set_tests_properties(fg_inspect_${model} PROPERTIES LABELS unit)
endforeach()
```
<!-- context:end -->

## Connections
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - `references` [INFERRED]
- [[testsCMakeLists.txt]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_43