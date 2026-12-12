---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 211"
location: "L381"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# .range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:381](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:381)

```cpp
  void range(std::span<const fg::Box3> boxes, std::span<fg::eval::Range> out) const override {
    within.range(boxes, out);
  }
```
<!-- context:end -->

## Connections
- [[dot-range()_2]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[Range_6]] - `references` [EXTRACTED]
- [[SlowOnOneSide]] - `method` [EXTRACTED]
- [[span_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211