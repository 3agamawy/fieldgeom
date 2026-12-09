---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Community 22"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_22
---

# radial()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:48)

```cpp
// The unit vector from the z axis towards p. A point on the axis gets +x: every direction is
// equally good there, and a fixed one keeps the answer repeatable.
IVec3 radial(const IVec3& p) {
  IVec3 u;
  if (!direction({p.x, p.y, Interval(0.0)}, u)) {
    return kAlongX;
  }
  return {u.x, u.y, Interval(0.0)};
}
```
<!-- context:end -->

## Connections
- [[dot-direction()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[cone_foot()]] - `calls` [EXTRACTED]
- [[cylinder_foot()]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[torus_foot()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_22