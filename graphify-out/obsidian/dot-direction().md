---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 22"
location: "L86"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_22
---

# .direction()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:86](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:86)

```cpp
  // A direction counts by how far it reaches at the far end of the part.
  void direction(Vec3 d) { vector(reach_ * turned(d)); }
```
<!-- context:end -->

## Connections
- [[dot-edge()_2]] - `calls` [EXTRACTED]
- [[dot-surface()_4]] - `calls` [EXTRACTED]
- [[dot-turned()_1]] - `calls` [EXTRACTED]
- [[dot-vector()_1]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[aim()]] - `calls` [INFERRED]
- [[capsule_foot()]] - `calls` [INFERRED]
- [[eval()]] - `calls` [INFERRED]
- [[in_ruled()]] - `calls` [INFERRED]
- [[in_sphere()]] - `calls` [INFERRED]
- [[leaf_eval()]] - `calls` [INFERRED]
- [[normal_at()]] - `calls` [INFERRED]
- [[plane_foot()]] - `calls` [INFERRED]
- [[prepare_torus_rings()]] - `calls` [INFERRED]
- [[radial()]] - `calls` [INFERRED]
- [[sphere_foot()]] - `calls` [INFERRED]
- [[torus_along_ring()]] - `calls` [INFERRED]
- [[torus_foot()]] - `calls` [INFERRED]
- [[torus_to_ring()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_22