---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# u

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:24](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:24)

```cpp
  IVec3 d;  // Ray, Ruling: the way it runs. Arc: from the centre to its start
  IVec3 o;  // Ruling: a point of the axis. Arc: the centre
  IVec3 u;  // Ruling: from the axis towards the path. Arc: from the centre to its end
```
<!-- context:end -->

## Connections
- [[Path]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders