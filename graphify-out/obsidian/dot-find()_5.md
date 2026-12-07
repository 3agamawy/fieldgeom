---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 204"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_204
---

# .find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:37](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:37)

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
- [[Scratch_2]] - `method` [EXTRACTED]
- [[uint32_t_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_204