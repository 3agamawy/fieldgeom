---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 197"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_197
---

# all_files()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:114](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:114)

```cpp
// Each file of the table is a variable of its own, set up by a function of its own that is not
// optimized. As one initializer, and later as one function, the table ran MSVC out of heap space
// (C1060).
std::vector<XFile>& all_files() {
  static std::vector<XFile> all;
  return all;
}
```
<!-- context:end -->

## Connections
- [[XFile]] - `references` [EXTRACTED]
- [[add_file()]] - `calls` [EXTRACTED]
- [[expected_files()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[vector_47]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_197