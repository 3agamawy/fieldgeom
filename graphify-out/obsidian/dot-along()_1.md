---
source_file: "src/mesh/faces.cpp"
type: "code"
community: "Community 145"
location: "L120"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# .along()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[faces.cpp]] · [src/mesh/faces.cpp:120](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp:120)

```cpp
  Vec3 along(const Side& side, double lo, double hi) const {
    return places_[side.first] + 0.5 * (lo + hi) * (places_[side.second] - places_[side.first]);
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_8]] - `calls` [EXTRACTED]
- [[Cutter]] - `method` [EXTRACTED]
- [[Side_6]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145