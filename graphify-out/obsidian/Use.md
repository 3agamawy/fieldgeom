---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 193"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_193
---

# Use

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:127](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:127)

```cpp
// One of the two faces at an edge.
struct Use {
  std::uint32_t carrier = 0;
  bool out = true;      // the surface's normal points out of the material
  bool forward = true;  // the loop runs along the curve
  Vec3 probe;           // a point of the face beside the edge
};
```
<!-- context:end -->

## Connections
- [[dot-use_of()]] - `references` [EXTRACTED]
- [[Edge_3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[carrier_1]] - `defines` [EXTRACTED]
- [[forward_1]] - `defines` [EXTRACTED]
- [[out_4]] - `defines` [EXTRACTED]
- [[probe_1]] - `defines` [EXTRACTED]
- [[table.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_193