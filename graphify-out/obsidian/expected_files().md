---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 102"
location: "L113"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_102
---

# expected_files()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:113](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:113)

```cpp
// One statement for each file. As one initializer the table ran MSVC out of heap space (C1060)
// when the 51st file was added.
const std::vector<XFile>& expected_files() {
  static const std::vector<XFile> files = [] {
    std::vector<XFile> all;
#define FG_EXPECTED_FILE(...) all.push_back(XFile __VA_ARGS__);
#include "step/expected_models.inc"
#undef FG_EXPECTED_FILE
    return all;
  }();
  return files;
}
```
<!-- context:end -->

## Connections
- [[TEST_P()]] - `calls` [EXTRACTED]
- [[XFile]] - `references` [EXTRACTED]
- [[file_label()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[vector_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_102