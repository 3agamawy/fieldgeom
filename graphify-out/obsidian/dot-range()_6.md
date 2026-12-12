---
source_file: "tests/budget_test.cpp"
type: "code"
community: "Community 330"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_330
---

# .range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget_test.cpp]] · [tests/budget_test.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/tests/budget_test.cpp:36)

```cpp
  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override {
    inner_->range(boxes, out);
  }
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Planted]] - `method` [EXTRACTED]
- [[Range_8]] - `references` [EXTRACTED]
- [[span_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_330