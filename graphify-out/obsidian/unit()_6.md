---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L237"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# unit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:237](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:237)

```cpp
Vec3 unit(const Vec3& v) { return v / norm(v); }
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[end_of()]] - `calls` [EXTRACTED]
- [[find_ends()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246