---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L86"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_41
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
- [[dot-curve()_2]] - `calls` [EXTRACTED]
- [[dot-surface()_4]] - `calls` [EXTRACTED]
- [[dot-swept()_1]] - `calls` [EXTRACTED]
- [[dot-turned()_1]] - `calls` [EXTRACTED]
- [[dot-vector()_1]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[capsule_foot()]] - `calls` [INFERRED]
- [[eval()]] - `calls` [INFERRED]
- [[leaf_eval()]] - `calls` [INFERRED]
- [[plane_foot()]] - `calls` [INFERRED]
- [[prepare_torus_rings()]] - `calls` [INFERRED]
- [[radial()]] - `calls` [INFERRED]
- [[sphere_foot()]] - `calls` [INFERRED]
- [[torus_foot()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_41