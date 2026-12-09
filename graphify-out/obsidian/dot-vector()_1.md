---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 320"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_320
---

# .vector()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:78](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:78)

```cpp
  void vector(Vec3 v) {
    length(v.x);
    length(v.y);
    length(v.z);
  }
```
<!-- context:end -->

## Connections
- [[dot-direction()]] - `calls` [EXTRACTED]
- [[dot-length()]] - `calls` [EXTRACTED]
- [[dot-point()_1]] - `calls` [EXTRACTED]
- [[dot-two_way()]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_320