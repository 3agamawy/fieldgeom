---
source_file: "tests/oracle_test.cpp"
type: "code"
community: "Community 316"
location: "L193"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_316
---

# read_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[oracle_test.cpp]] · [tests/oracle_test.cpp:193](vscode://file/C:/Users/3agamawy/fieldgeom/tests/oracle_test.cpp:193)

```cpp
std::string read_file(const std::filesystem::path& path) {
  std::ifstream in(path, std::ios::binary);
  std::ostringstream all;
  all << in.rdbuf();
  return all.str();
}
```
<!-- context:end -->

## Connections
- [[TEST()_21]] - `calls` [EXTRACTED]
- [[oracle_test.cpp]] - `contains` [EXTRACTED]
- [[path_1]] - `references` [EXTRACTED]
- [[string_68]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_316