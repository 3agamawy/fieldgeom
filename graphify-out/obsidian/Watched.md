---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 364"
location: "L311"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_364
---

# Watched

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:311](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:311)

```cpp
// plans/VIEWER_FIXES.md, item 8. The bar of a drawing never goes back and names its round; a
// picture after every round (asked for at once here) leaves the finished surface as it is; and
// the time of each step is counted.
struct Watched final : fg::JobContext {
  std::vector<std::pair<std::string, double>> said;
  void report(std::string_view stage, double fraction) override {
    said.emplace_back(std::string(stage), fraction);
  }
  bool cancelled() const override { return false; }
};
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_1]] - `method` [EXTRACTED]
- [[dot-report()_4]] - `method` [EXTRACTED]
- [[JobContext]] - `inherits` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[pair_8]] - `references` [EXTRACTED]
- [[said_1]] - `defines` [EXTRACTED]
- [[string_101]] - `references` [EXTRACTED]
- [[vector_114]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_364