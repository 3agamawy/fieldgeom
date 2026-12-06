---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Real Files Tests"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# expected_files()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:111](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:111)

```cpp
const std::vector<XFile>& expected_files() {
  static const std::vector<XFile> files = {
#include "step/expected_models.inc"
  };
  return files;
}
```
<!-- context:end -->

## Connections
- [[TEST_P()]] - `calls` [EXTRACTED]
- [[XFile]] - `references` [EXTRACTED]
- [[file_label()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[vector_65]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests