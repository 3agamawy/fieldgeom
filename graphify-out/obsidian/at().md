---
source_file: "src/mesh/elements.cpp"
type: "code"
community: "Community 154"
location: "L13"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[elements.cpp]] · [src/mesh/elements.cpp:13](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.cpp:13)

```cpp
double& at(Vec3& v, int k) { return k == 0 ? v.x : k == 1 ? v.y : v.z; }
```
<!-- context:end -->

## Connections
- [[dot-see()]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[elements.cpp]] - `contains` [EXTRACTED]
- [[extent_of()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_154