---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 221"
location: "L107"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_221
---

# .range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:107](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:107)

```cpp
  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override {
    (boxes_ && design_->whole() && known() ? faces_ : formula_)->range(boxes, out);
  }
```
<!-- context:end -->

## Connections
- [[dot-known()_2]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[DesignEvaluator]] - `method` [EXTRACTED]
- [[Range_5]] - `references` [EXTRACTED]
- [[span_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_221