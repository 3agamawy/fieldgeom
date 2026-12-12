---
source_file: "src/view/direct.cpp"
type: "code"
community: "Community 345"
location: "L133"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_345
---

# inside()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.cpp]] · [src/view/direct.cpp:133](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/direct.cpp:133)

```cpp
bool inside(const eval::Sample& s) { return s.value < -s.error_bound; }
```
<!-- context:end -->

## Connections
- [[Sample_30]] - `references` [EXTRACTED]
- [[direct.cpp]] - `contains` [EXTRACTED]
- [[direct_view()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_345