---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 128"
location: "L139"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_128
---

# read_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:139](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:139)

```cpp
// ---------------------------------------------------------------- helpers
std::string read_file(const std::string& name) {
  std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/step/" + name, std::ios::binary);
  std::ostringstream s;
  s << in.rdbuf();
  return s.str();
}
```
<!-- context:end -->

## Connections
- [[TEST()_3]] - `calls` [EXTRACTED]
- [[import()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[string_12]] - `references` [EXTRACTED]
- [[with_spline_surface()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_128