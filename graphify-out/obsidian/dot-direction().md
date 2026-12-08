---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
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
- [[dot-edge()_2]] - `calls` [EXTRACTED]
- [[dot-surface()_4]] - `calls` [EXTRACTED]
- [[dot-turned()_1]] - `calls` [EXTRACTED]
- [[dot-vector()_1]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[prepare_torus_rings()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_41