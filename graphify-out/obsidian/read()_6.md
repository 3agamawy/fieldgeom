---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:48)

```cpp
std::string read(const std::string& folder, const std::string& name) {
  std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/" + folder + "/" + name, std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(in), {});
}
```
<!-- context:end -->

## Connections
- [[TEST()_49]] - `calls` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `contains` [EXTRACTED]
- [[string_134]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67