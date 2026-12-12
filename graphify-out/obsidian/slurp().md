---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# slurp()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:44](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:44)

```cpp
std::string slurp(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  return {std::istreambuf_iterator<char>(in), {}};
}
```
<!-- context:end -->

## Connections
- [[dot-load_shape()]] - `calls` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[step()_1]] - `calls` [EXTRACTED]
- [[string_113]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43