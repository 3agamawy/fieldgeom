---
source_file: "tests/report_test.cpp"
type: "code"
community: "Expected Edge Data"
location: "L234"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Edge_Data
---

# Box

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report_test.cpp]] · [tests/report_test.cpp:234](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:234)

```cpp
// ------------------------------------------------------------------------- the box of assemblies
// The total box against a walk of the tree written here: every edge of every placed part as a
// fine polyline, moved to where the part stands.
struct Box {
  fg::Vec3 min{1e300, 1e300, 1e300};
  fg::Vec3 max{-1e300, -1e300, -1e300};
  std::uint64_t placed = 0;
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[max]] - `defines` [EXTRACTED]
- [[min]] - `defines` [EXTRACTED]
- [[placed_2]] - `defines` [EXTRACTED]
- [[report_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t]] - `references` [EXTRACTED]
- [[walk()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Edge_Data