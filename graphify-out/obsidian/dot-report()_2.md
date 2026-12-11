---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 309"
location: "L313"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_309
---

# .report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:313](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:313)

```cpp
  void report(std::string_view stage, double fraction) override {
    said.emplace_back(std::string(stage), fraction);
  }
```
<!-- context:end -->

## Connections
- [[Watched]] - `method` [EXTRACTED]
- [[string_view_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_309