---
source_file: "tests/CMakeLists.txt"
type: "concept"
community: "Community 10"
location: "L34"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_10
---

# The tests are told where samples/ and the test data live

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[testsCMakeLists.txt|tests/CMakeLists.txt]] · [tests/CMakeLists.txt:34](vscode://file/C:/Users/3agamawy/fieldgeom/tests/CMakeLists.txt:34)

```cmake
target_link_libraries(fg_tests PRIVATE fieldgeom::fieldgeom fg_cli GTest::gtest_main)
```
<!-- context:end -->

## Connections
- [[P1 criterion 12 every real file under samples loads]] - `references` [INFERRED]
- [[Rule 6 generated STEP files are committed; files from elsewhere stay in samples and their tests are skipped when absent]] - `references` [INFERRED]
- [[real_files_test.cpp]] - `references` [INFERRED]
- [[testsCMakeLists.txt]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_10