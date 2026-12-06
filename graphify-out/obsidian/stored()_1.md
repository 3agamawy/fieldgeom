---
source_file: "tests/feature_test.cpp"
type: "code"
community: "Expected Face Loops"
location: "L115"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# stored()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature_test.cpp]] · [tests/feature_test.cpp:115](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:115)

```cpp
std::string stored(const std::string& name) {
  std::ifstream in(std::filesystem::path(FG_TEST_DATA_DIR) / "shape" / name, std::ios::binary);
  std::ostringstream all;
  all << in.rdbuf();
  return all.str();
}
```
<!-- context:end -->

## Connections
- [[TEST()_21]] - `calls` [EXTRACTED]
- [[feature_test.cpp]] - `contains` [EXTRACTED]
- [[string_55]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops