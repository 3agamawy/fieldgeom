---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# fresh_folder()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:51)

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
- [[TEST()_3]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[path_3]] - `references` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan