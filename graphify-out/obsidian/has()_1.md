---
source_file: "tests/graph_test.cpp"
type: "code"
community: "Community 178"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_178
---

# has()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph_test.cpp]] · [tests/graph_test.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/tests/graph_test.cpp:49)

```cpp
bool has(const std::vector<std::string>& list, const std::string& code) {
  return std::find(list.begin(), list.end(), code) != list.end();
}
```
<!-- context:end -->

## Connections
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[graph_test.cpp]] - `contains` [EXTRACTED]
- [[string_32]] - `references` [EXTRACTED]
- [[vector_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_178