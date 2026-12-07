---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 120"
location: "L1116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_120
---

# Seen

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:1116](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:1116)

```cpp
  struct Seen {
    FaceRef ref;
    Foot foot;
    double lower = 0.0;
    Tri in = Tri::Maybe;
  };
```
<!-- context:end -->

## Connections
- [[FaceRef_1]] - `references` [EXTRACTED]
- [[Foot_2]] - `references` [EXTRACTED]
- [[Task]] - `contains` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[foot_3]] - `defines` [EXTRACTED]
- [[in]] - `defines` [EXTRACTED]
- [[lower_2]] - `defines` [EXTRACTED]
- [[ref_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_120