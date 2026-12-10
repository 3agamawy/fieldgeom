---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 193"
location: "L133"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_193
---

# Edge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:133](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:133)

```cpp
struct Edge {
  std::uint32_t curve = 0;
  double t0 = 0.0, t1 = 0.0;
  std::uint32_t c0 = 0, c1 = 0;
  std::array<Use, 2> use;
};
```
<!-- context:end -->

## Connections
- [[Builder_1]] - `references` [EXTRACTED]
- [[Use]] - `references` [EXTRACTED]
- [[array_6]] - `references` [EXTRACTED]
- [[c0]] - `defines` [EXTRACTED]
- [[c1]] - `defines` [EXTRACTED]
- [[curve_11]] - `defines` [EXTRACTED]
- [[t0_3]] - `defines` [EXTRACTED]
- [[t1_3]] - `defines` [EXTRACTED]
- [[table.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_38]] - `references` [EXTRACTED]
- [[use_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_193