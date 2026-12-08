---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 169"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# .point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:83](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:83)

```cpp
  void point(Vec3 p) { vector(to_local(*frame_, p)); }
```
<!-- context:end -->

## Connections
- [[dot-all()_1]] - `calls` [INFERRED]
- [[dot-edge()_2]] - `calls` [EXTRACTED]
- [[dot-face()_2]] - `calls` [INFERRED]
- [[dot-surface()_3]] - `calls` [EXTRACTED]
- [[dot-tip()]] - `calls` [INFERRED]
- [[dot-vector()_1]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_169