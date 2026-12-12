---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# step()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:48)

```cpp
std::string step(const std::string& name) {
  return slurp(std::string(FG_TEST_DATA_DIR) + "/step/" + name);
}
```
<!-- context:end -->

## Connections
- [[dot-load()_2]] - `calls` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[slurp()]] - `calls` [EXTRACTED]
- [[string_113]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43