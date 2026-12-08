---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 187"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_187
---

# turned()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:32)

```cpp
Vec3 turned(const Frame3& f, Vec3 d) { return d.x * f.x + d.y * f.y + d.z * f.z; }
```
<!-- context:end -->

## Connections
- [[dot-build()_2]] - `calls` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[inside()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_187