---
source_file: "bench/face_work.cpp"
type: "code"
community: "Community 211"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# .range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_work.cpp]] · [bench/face_work.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/bench/face_work.cpp:51)

```cpp
  void range(std::span<const fg::Box3> boxes, std::span<fg::eval::Range> out) const override {
    within.range(boxes, out);
  }
```
<!-- context:end -->

## Connections
- [[dot-range()_2]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[Range_7]] - `references` [EXTRACTED]
- [[Watch]] - `method` [EXTRACTED]
- [[span_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211