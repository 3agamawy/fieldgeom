---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L266"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_result_free()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:266](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:266)

```cpp
FG_OUT void fg_result_free(void* result) { delete static_cast<api::SimulationResult*>(result); }
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85