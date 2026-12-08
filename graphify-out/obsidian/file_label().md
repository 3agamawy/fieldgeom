---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 102"
location: "L453"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_102
---

# file_label()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:453](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:453)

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
- [[size_t_1]] - `references` [EXTRACTED]
- [[string_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_102