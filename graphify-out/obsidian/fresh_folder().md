---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 234"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_234
---

# fresh_folder()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:53](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:53)

```cpp
// A folder of its own for one test, empty at the start.
fs::path fresh_folder(const std::string& name) {
  const fs::path dir = fs::path(testing::TempDir()) / ("fg_cli_test_" + name);
  fs::remove_all(dir);
  return dir;
}
```
<!-- context:end -->

## Connections
- [[TEST()_6]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[path_6]] - `references` [EXTRACTED]
- [[string_54]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_234