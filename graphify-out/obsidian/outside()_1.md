---
source_file: "src/view/direct.cpp"
type: "code"
community: "Community 345"
location: "L134"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_345
---

# outside()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.cpp]] · [src/view/direct.cpp:134](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/direct.cpp:134)

```cpp
bool outside(const eval::Sample& s) { return s.value > s.error_bound; }
```
<!-- context:end -->

## Connections
- [[Sample_30]] - `references` [EXTRACTED]
- [[direct.cpp]] - `contains` [EXTRACTED]
- [[direct_view()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_345