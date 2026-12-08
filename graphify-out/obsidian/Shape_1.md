---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 25"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_25
---

# Shape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:23)

```cpp
// A simple shape in its place, in float64: q = turn * (p - at), and sizes in world millimetres.
struct Shape {
  double at[3] = {0.0, 0.0, 0.0};
  double turn[3][3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
  double k[4] = {0.0, 0.0, 0.0, 0.0};
  double round = 0.0;  // of a plate
  std::uint32_t kind = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-along()_1]] - `references` [EXTRACTED]
- [[dot-at()_3]] - `references` [EXTRACTED]
- [[dot-corners()]] - `references` [EXTRACTED]
- [[dot-find_one()]] - `references` [EXTRACTED]
- [[dot-leaf()_2]] - `references` [EXTRACTED]
- [[dot-open_faces()]] - `references` [EXTRACTED]
- [[dot-rounded()]] - `references` [EXTRACTED]
- [[dot-same()]] - `references` [EXTRACTED]
- [[dot-same_turn()]] - `references` [EXTRACTED]
- [[dot-size_of()]] - `references` [EXTRACTED]
- [[dot-turned()]] - `references` [EXTRACTED]
- [[Group_1]] - `references` [EXTRACTED]
- [[Plate]] - `references` [EXTRACTED]
- [[at_9]] - `defines` [EXTRACTED]
- [[formula.cpp]] - `contains` [EXTRACTED]
- [[k_4]] - `defines` [EXTRACTED]
- [[kind_15]] - `defines` [EXTRACTED]
- [[round_2]] - `defines` [EXTRACTED]
- [[shape_of()_1]] - `references` [EXTRACTED]
- [[step_of()]] - `references` [EXTRACTED]
- [[turn_4]] - `defines` [EXTRACTED]
- [[uint32_t_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_25