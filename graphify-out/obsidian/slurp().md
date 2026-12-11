---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# slurp()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:35)

```cpp
std::string slurp(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  return {std::istreambuf_iterator<char>(in), {}};
}
```
<!-- context:end -->

## Connections
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[step()]] - `calls` [EXTRACTED]
- [[string_94]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43