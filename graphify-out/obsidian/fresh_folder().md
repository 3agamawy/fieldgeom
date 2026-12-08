---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 175"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_175
---

# fresh_folder()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:52](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:52)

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
- [[TEST()_5]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[path_7]] - `references` [EXTRACTED]
- [[string_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_175