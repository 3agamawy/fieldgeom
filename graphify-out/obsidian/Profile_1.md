---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 190"
location: "L171"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# Profile

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:171](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:171)

```cpp
// The curve that a surface of revolution or of extrusion sweeps, as pieces.
struct Profile {
  int degree = 1;
  std::vector<double> cuts;
  std::vector<Control> points;  // degree + 1 for each piece
};
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[cuts]] - `defines` [EXTRACTED]
- [[degree_1]] - `defines` [EXTRACTED]
- [[ellipse()]] - `references` [EXTRACTED]
- [[keep_one_stretch()]] - `references` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[points_10]] - `defines` [EXTRACTED]
- [[profile_of()]] - `references` [EXTRACTED]
- [[vector_44]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190