---
source_file: "tests/shape_v1_test.cpp"
type: "code"
community: "Community 217"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_v1_test.cpp]] · [tests/shape_v1_test.cpp:28](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_v1_test.cpp:28)

```cpp
std::string read(const fs::path& file) {
  std::ifstream in(file, std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(in), {});
}
```
<!-- context:end -->

## Connections
- [[TEST()_15]] - `calls` [EXTRACTED]
- [[path_4]] - `references` [EXTRACTED]
- [[shape_v1_test.cpp]] - `contains` [EXTRACTED]
- [[string_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217