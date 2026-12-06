---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Real Files Tests"
location: "L440"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# file_label()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:440](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:440)

```cpp
std::string file_label(const ::testing::TestParamInfo<std::size_t>& info) {
  std::string s = expected_files()[info.param].name;
  s = s.substr(0, s.find('.'));
  for (char& c : s) {
    if (!std::isalnum(static_cast<unsigned char>(c))) c = '_';
  }
  return s;
}
```
<!-- context:end -->

## Connections
- [[TestParamInfo]] - `references` [EXTRACTED]
- [[expected_files()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_2]] - `references` [EXTRACTED]
- [[string_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests