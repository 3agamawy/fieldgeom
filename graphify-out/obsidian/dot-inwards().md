---
source_file: "src/mesh/faces.cpp"
type: "code"
community: "Community 145"
location: "L123"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# .inwards()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[faces.cpp]] · [src/mesh/faces.cpp:123](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp:123)

```cpp
  Vec3 inwards(const Vec3& p, std::uint32_t t) const {
    const Triangle c = corners(t);
    return p + kInwards * ((places_[c[0]] + places_[c[1]] + places_[c[2]]) / 3.0 - p);
  }
```
<!-- context:end -->

## Connections
- [[dot-corners()]] - `calls` [EXTRACTED]
- [[dot-run()_8]] - `calls` [EXTRACTED]
- [[Cutter]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145