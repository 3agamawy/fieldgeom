---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 77"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_77
---

# add_capped()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:21)

```cpp
std::uint64_t add_capped(std::uint64_t a, std::uint64_t b) { return std::min(kCountLimit, a + b); }
```
<!-- context:end -->

## Connections
- [[dot-count()_3]] - `calls` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_49]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_77