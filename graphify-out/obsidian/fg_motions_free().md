---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L226"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_motions_free()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:226](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:226)

```cpp
FG_OUT void fg_motions_free(void* motions) { delete static_cast<Motions*>(motions); }
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85