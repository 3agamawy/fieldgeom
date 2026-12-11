---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L623"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# Face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:623](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:623)

```cpp
  struct Face {
    std::uint32_t carrier = 0;
    bool out = true;
    std::vector<Loop> loops;
    Vec3 probe;
  };
```
<!-- context:end -->

## Connections
- [[dot-origin()]] - `references` [EXTRACTED]
- [[Builder_1]] - `contains` [EXTRACTED]
- [[Loop_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[carrier_1]] - `defines` [EXTRACTED]
- [[loops_1]] - `defines` [EXTRACTED]
- [[out_4]] - `defines` [EXTRACTED]
- [[probe_1]] - `defines` [EXTRACTED]
- [[uint32_t_34]] - `references` [EXTRACTED]
- [[vector_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20