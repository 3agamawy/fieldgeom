---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Community 22"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_22
---

# sphere_foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:65)

```cpp
Foot sphere_foot(const Params& k, const IVec3& p) {
  IVec3 u;
  if (!direction(p, u)) {
    u = kAlongX;  // the centre
  }
  return {Interval(k[0]) * u, u.mid(), 0};
}
```
<!-- context:end -->

## Connections
- [[dot-direction()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[Foot_2]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Params_3]] - `references` [EXTRACTED]
- [[foot()_2]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_22