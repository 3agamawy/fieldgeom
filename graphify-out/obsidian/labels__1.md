---
source_file: "src/mesh/faces.cpp"
type: "code"
community: "Community 145"
location: "L231"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# labels_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[faces.cpp]] · [src/mesh/faces.cpp:231](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp:231)

```cpp
  std::vector<Vec3> places_;             // different places, the cuts behind the corners
  std::vector<std::uint32_t> place_of_;  // by corner
  std::vector<Triangle> labels_;         // by triangle: the face at each of its corners
```
<!-- context:end -->

## Connections
- [[Cutter]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145