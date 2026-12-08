---
source_file: "tests/oracle_test.cpp"
type: "code"
community: "Community 173"
location: "L189"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# file_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[oracle_test.cpp]] · [tests/oracle_test.cpp:189](vscode://file/C:/Users/3agamawy/fieldgeom/tests/oracle_test.cpp:189)

```cpp
std::filesystem::path file_of(const Case& c) {
  return std::filesystem::path(FG_TEST_DATA_DIR) / "oracle" / (std::string(c.id) + ".shape.json");
}
```
<!-- context:end -->

## Connections
- [[Case_2]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[oracle_test.cpp]] - `contains` [EXTRACTED]
- [[path_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173