---
source_file: "tests/curve_edges_test.cpp"
type: "code"
community: "Community 34"
location: "L457"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_34
---

# has()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curve_edges_test.cpp]] · [tests/curve_edges_test.cpp:457](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:457)

```cpp
bool has(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}
```
<!-- context:end -->

## Connections
- [[TEST()_19]] - `calls` [EXTRACTED]
- [[curve_edges_test.cpp]] - `contains` [EXTRACTED]
- [[string_77]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_34