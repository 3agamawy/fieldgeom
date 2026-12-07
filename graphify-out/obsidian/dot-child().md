---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 120"
location: "L1110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_120
---

# .child()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:1110](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:1110)

```cpp
  static Vec3 child(const Vec3& c, double quarter, std::uint32_t i) {
    return {c.x + ((i & 1U) != 0 ? quarter : -quarter), c.y + ((i & 2U) != 0 ? quarter : -quarter),
            c.z + ((i & 4U) != 0 ? quarter : -quarter)};
  }
```
<!-- context:end -->

## Connections
- [[dot-visit()]] - `calls` [EXTRACTED]
- [[Task]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[uint32_t_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_120