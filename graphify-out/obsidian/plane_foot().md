---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# plane_foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:57](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:57)

```cpp
Foot plane_foot(const Params& k, const IVec3& p) {
  const IVec3 n{Interval(k[0]), Interval(k[1]), Interval(k[2])};
  const Interval s = (dot(n, p) - Interval(k[3])) / sqr_norm(n);
  IVec3 unit = kAlongX;
  direction(n, unit);
  return {p - s * n, unit.mid(), 0};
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
- [[sqr_norm()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders