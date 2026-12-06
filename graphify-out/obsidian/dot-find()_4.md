---
source_file: "src/brep/check.cpp"
type: "code"
community: "Topology Scratch State"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Topology_Scratch_State
---

# .find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.cpp]] · [src/brep/check.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:36)

```cpp
  std::uint32_t find(std::uint32_t a) {
    while (parent[a] != a) {
      parent[a] = parent[parent[a]];
      a = parent[a];
    }
    return a;
  }
```
<!-- context:end -->

## Connections
- [[Scratch_1]] - `method` [EXTRACTED]
- [[uint32_t_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Topology_Scratch_State