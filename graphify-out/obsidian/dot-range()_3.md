---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 221"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_221
---

# .range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:78](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:78)

```cpp
  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override {
    faces_->range(boxes, out);
  }
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[DesignEvaluator]] - `method` [EXTRACTED]
- [[Range]] - `references` [EXTRACTED]
- [[span_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_221