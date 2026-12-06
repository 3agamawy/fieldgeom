---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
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
- [[dot-mid()]] - `calls` [INFERRED]
- [[Foot_1]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Params_2]] - `references` [EXTRACTED]
- [[direction()]] - `calls` [INFERRED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders