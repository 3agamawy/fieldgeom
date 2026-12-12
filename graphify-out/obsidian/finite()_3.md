---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 40"
location: "L231"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# finite()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:231](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:231)

```cpp
bool finite(const Vec3& v) {
  return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
}
```
<!-- context:end -->

## Connections
- [[Sweptmake()]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40