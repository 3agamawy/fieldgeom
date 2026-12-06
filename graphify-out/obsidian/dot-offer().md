---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Generator Geometry"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# .offer()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:29](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:29)

```cpp
  void offer(const Interval& sqr_distance, const Foot& foot) {
    if (!any_ || sqr_distance.hi() < key_) {
      any_ = true;
      key_ = sqr_distance.lo();
      foot_ = foot;
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Foot_1]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Nearest_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry