---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# Line

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:43](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:43)

```cpp
// A straight line followed through the air (or, with `inside`, through the material) in steps
// that the field proves free, until the surface is met or the line has run out.
struct Line {
  Vec3 origin;
  Vec3 way;  // of length 1
  double t_max = 0.0;
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[follow()_2]] - `references` [EXTRACTED]
- [[origin_2]] - `defines` [EXTRACTED]
- [[t_max]] - `defines` [EXTRACTED]
- [[way_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211