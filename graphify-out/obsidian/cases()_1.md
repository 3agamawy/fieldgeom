---
source_file: "tests/curve_edges_test.cpp"
type: "code"
community: "Community 34"
location: "L150"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_34
---

# cases()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curve_edges_test.cpp]] · [tests/curve_edges_test.cpp:150](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:150)

```cpp
const std::vector<std::unique_ptr<Case>>& cases() {
  static std::vector<std::unique_ptr<Case>> all;
  if (all.empty()) {
    for (const char* file : kWritten) {
      all.push_back(make_case(file, false));
    }
    for (const char* file : kRewritten) {
      all.push_back(make_case(file, true));
    }
  }
  return all;
}
```
<!-- context:end -->

## Connections
- [[Case_1]] - `references` [EXTRACTED]
- [[TEST()_29]] - `calls` [EXTRACTED]
- [[curve_edges_test.cpp]] - `contains` [EXTRACTED]
- [[make_case()]] - `calls` [EXTRACTED]
- [[unique_ptr_12]] - `references` [EXTRACTED]
- [[vector_103]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_34