---
source_file: "src/step/part21.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# Data

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:110](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:110)

```cpp
  enum class Mode { Header, Data };
```
<!-- context:end -->

## Connections
- [[Builder]] - `references` [EXTRACTED]
- [[FaceSet_1]] - `references` [EXTRACTED]
- [[Mode]] - `case_of` [EXTRACTED]
- [[by_rays()]] - `references` [EXTRACTED]
- [[cross_edge()]] - `references` [EXTRACTED]
- [[edge_sign()]] - `references` [EXTRACTED]
- [[hit_face()]] - `references` [EXTRACTED]
- [[in_plane()]] - `references` [EXTRACTED]
- [[in_ruled()]] - `references` [EXTRACTED]
- [[in_sphere()]] - `references` [EXTRACTED]
- [[in_trim()]] - `references` [EXTRACTED]
- [[odd()]] - `references` [EXTRACTED]
- [[prepare_sphere()]] - `references` [EXTRACTED]
- [[prepare_torus()]] - `references` [EXTRACTED]
- [[vertex_sign()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders